#define LOG_TAG "OemVehicleCarDataConverter"

#include "OemVehicleHalCarDataConverter.h"
#include "OemVehicleHalCarInfoDefine.h"
#include "DefaultConfigCar.h"
#include <logger.h>
#include <OemVehicleHalCar.h>

#define SUCCESS 0
#define PROPERTY_NOT_FOUND 1
#define TRUE 1
#define FALSE 0

#define SPEED 207

namespace vendor {
namespace panasonic {
namespace hardware {
namespace automotive {
namespace vehicle_m {
namespace V1_0 {

namespace impl {
namespace Car {

float g_fuel_capacity = 56.0F;
float s_accumulated_distance[4] = {0.0F};
uint32_t s_sample_count = 0U;
int64_t s_wheel_ticks[4] = {0};

OemVehicleCarDataConverter::OemVehicleCarDataConverter()
{
    ACLOGD("INIT OemVehicleCarDataConverter");
}

OemVehicleCarDataConverter::~OemVehicleCarDataConverter()
{
    ACLOGD("DEINIT OemVehicleCarDataConverter");
}

int32_t OemVehicleCarDataConverter::get_Propertyinfo(const int32_t Property_ID,int &changemode,int &access) const
{
    for(auto& it : kVehiclePropertiesCar){
        const VehiclePropConfig cfg = it.config;
        // ACLOGD("[%s]Property ID = %d ,cfg.prop = %d, finding..", __FUNCTION__,Property_ID,(int)cfg.prop);
        if((int)cfg.prop == Property_ID) {
            changemode = static_cast<int>(cfg.changeMode);
            access = static_cast<int>(cfg.access);
            return SUCCESS;
        }
    }
    return PROPERTY_NOT_FOUND;
}

int32_t OemVehicleCarDataConverter::get_configArray(const int32_t Property_ID,std::vector<int32_t> &configArray) const
{
    for(auto& it : kVehiclePropertiesCar){
        const VehiclePropConfig cfg = it.config;
        if((int)cfg.prop == Property_ID) {
            configArray = cfg.configArray;
            return SUCCESS;
        }
    }
    return PROPERTY_NOT_FOUND;
}

StatusCode OemVehicleCarDataConverter::Read_main_proc(VehiclePropData &inValue , const uint32_t canid) {

    const int32_t inProperty_ID = inValue.getProp();
    int inchangemode;
    int inaccess = 0;
    int32_t ret = SUCCESS;

    ret = get_Propertyinfo(inProperty_ID,inchangemode,inaccess);
    if(ret != SUCCESS) {
        ACLOGE("[%s]Property ID = %d , No such VehiclePropty", __FUNCTION__,inProperty_ID);
        return StatusCode::INVALID_ARG;
    }

    // ACLOGD("Property ID: %d", inValue.prop);

    if(inchangemode == static_cast<int>(VehiclePropertyChangeMode::STATIC)){
        // ACLOGD("we get STATIC type !!");
        return Mode_static_read_proc(inValue);
    }
    else if(inchangemode == static_cast<int>(VehiclePropertyChangeMode::ON_CHANGE)){
        //ACLOGD("we get ON_CHANGE type !!");
        return Mode_onchange_read_proc(inValue,canid);
    }
    else {//(inchangemode == static_cast<int>(VehiclePropertyChangeMode::CONTINUOUS))
        //ACLOGD("we get CONTINUOUS type !!");
        return Mode_continus_read_proc(inValue,canid);
    }

}

StatusCode OemVehicleCarDataConverter::Write_main_proc(VehiclePropValue &inValue) {

    const int32_t inProperty_ID = (int)inValue.prop;
    int inchangemode;
    int inaccess = 0;
    int32_t ret = SUCCESS;

    ret = get_Propertyinfo(inProperty_ID,inchangemode,inaccess);
    if(ret != SUCCESS) {
        ACLOGE("[%s]Property ID = %d , No such VehiclePropty", __FUNCTION__,inProperty_ID);
        return StatusCode::INVALID_ARG;
    }

    // ACLOGD("Property ID: %d", inValue.prop);

    if(inaccess != static_cast<int>(VehiclePropertyAccess::READ))
    {
        if(inchangemode == static_cast<int>(VehiclePropertyChangeMode::STATIC)){
            //ACLOGD("we get STATIC type !!");
            return Mode_static_send_proc(inValue);
        }
        else if(inchangemode == static_cast<int>(VehiclePropertyChangeMode::ON_CHANGE)){
            //ACLOGD("we get ON_CHANGE type !!");
            return Mode_onchange_send_proc(inValue);
        }
        else {//(inchangemode == static_cast<int>(VehiclePropertyChangeMode::CONTINUOUS))
            //ACLOGD("we get CONTINUOUS type !!");
            return Mode_continus_send_proc(inValue);
        }
    }
    else{
        return StatusCode::INVALID_ARG;
    }
}

/***********************************************************************************
funtion name : Mode_static_send_proc

send target:
    Nothing

*************************************************************************************/
StatusCode OemVehicleCarDataConverter::Mode_static_send_proc(const VehiclePropValue &inValue) const {

    ACLOGE("[%s]Property ID = %d ,We dont have static Property need to send", __FUNCTION__, inValue.prop);
    return StatusCode::NOT_AVAILABLE;

}

/***********************************************************************************
funtion name : Mode_static_read_proc

get target:
    1.INFO_DRIVER_SEAT
    2.INFO_FUEL_CAPACITY
    3.INFO_FUEL_DOOR_LOCATION
    4.INFO_FUEL_TYPE
    5.INFO_MAKE
    6.INFO_MODEL
    7.INFO_MODEL_YEAR
    8.INFO_EXTERIOR_DIMENSIONS

*************************************************************************************/
StatusCode OemVehicleCarDataConverter::Mode_static_read_proc(VehiclePropData &inValue) const{
    const int32_t inProperty_ID = inValue.getProp();
    StatusCode ret = StatusCode::OK;

    switch (inProperty_ID) {
        case toInt(Aosp_VehicleProperty::INFO_DRIVER_SEAT): {
            const int Steering_Position = inValue.getInt32Values()[0]; // 0x40A Steering_Position

            if (Steering_Position == 0) { // LHD
                inValue.setInt32ValueAt(0U, SEAT_1_LEFT);
            } else if (Steering_Position == 1) { // RHD
                inValue.setInt32ValueAt(0U, SEAT_1_RIGHT);
            } else {
                ret = StatusCode::NOT_AVAILABLE;
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_FUEL_CAPACITY): {
            const int nwd = static_cast<int>(inValue.getFloatValues()[0]); // 0x40A DRIVE

            if (nwd == 0) { // 2WD
                inValue.setFloatValueAt(0U, 56.0F);  // 56L
            } else if (nwd == 1) { // 4WD
                inValue.setFloatValueAt(0U, 58.0F);  // 58L
            } else {
                ret = StatusCode::NOT_AVAILABLE;
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_FUEL_DOOR_LOCATION): {
            inValue.setInt32ValueAt(0U, FUEL_DOOR_REAR_LEFT);    // REAR_LEFT
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_FUEL_TYPE): {
            const int engine = inValue.getInt32Values()[0];     // 0x40A ENGINE

            if (engine == 0) { // Petrol_Engine
                inValue.setInt32ValueAt(0U, 1);                  // FUEL_TYPE_UNLEADED
            } else if ((engine > 0) && (engine < 4)) { // OTHER
                inValue.setInt32ValueAt(0U, 0);                  // FUEL_TYPE_UNKNOWN
            } else {
                ret = StatusCode::NOT_AVAILABLE;
            }
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_MAKE): {
            inValue.setStringValue("Mazda");
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_MODEL): {
            inValue.setStringValue("CDC");
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_MODEL_YEAR): {
            inValue.setInt32ValueAt(0U, 2025);
            break;
        }

        case toInt(Aosp_VehicleProperty::INFO_EXTERIOR_DIMENSIONS): {
            // int64_t Vehicle_Length = inValue.int32Values[0];//0x40A Vehicle_Length
            // int64_t Vehicle_Width = inValue.int32Values[1];//0x40A Vehicle_Width
            // int64_t Vehicle_Height = inValue.int32Values[2];//0x40A Vehicle_Height

            inValue.setInt32ValueAt(3U, 2085);   // [static]door mirror to mirror
            inValue.setInt32ValueAt(4U, 2815);   // [static]WB
            inValue.setInt32ValueAt(5U, 1605);   // [static]Tread-Fr
            inValue.setInt32ValueAt(6U, 1626);   // [static]Tread-Rr
            inValue.setInt32ValueAt(7U, 5500);   // [static]least radius of gyration

            break;
        }

        default:
            ret = StatusCode::NOT_AVAILABLE;
            break;
    }

    return ret;
}
/***********************************************************************************
funtion name : Mode_onchange_send_proc

send target:
    FUEL_DOOR_OPEN
    DOOR_LOCK
    DOOR_POS
    TIRE_PRESSURE_DISPLAY_UNITS
    VEHICLE_MAP_SERVICE

*************************************************************************************/
StatusCode OemVehicleCarDataConverter::Mode_onchange_send_proc(VehiclePropValue &inValue) const {

    const int32_t inProperty_ID = inValue.prop;

    if(inProperty_ID == toInt(Aosp_VehicleProperty::FUEL_DOOR_OPEN)){
        //do nothing
    }
    else if(inProperty_ID == toInt(Aosp_VehicleProperty::DOOR_LOCK)){
        //do nothing
    }
    else if(inProperty_ID == toInt(Aosp_VehicleProperty::DOOR_POS)){
        //do nothing
    }
    else if(inProperty_ID == toInt(Aosp_VehicleProperty::VEHICLE_MAP_SERVICE)){
        inValue.value.int32Values[0] = 0;
    }
    else{
        ACLOGE("Nothing to do ");
        return StatusCode::NOT_AVAILABLE;
    }
    return StatusCode::OK;

}
/***********************************************************************************
funtion name : Mode_onchange_read_proc

get taget:
    FUEL_LEVEL_LOW
    FUEL_DOOR_OPEN
    CURRENT_GEAR
    GEAR_SELECTION
    IGNITION_STATE
    PARKING_BRAKE_ON
    PARKING_BRAKE_AUTO_APPLY
    DOOR_LOCK
    DOOR_POS
    VEHICLE_MAP_SERVICE

*************************************************************************************/
StatusCode OemVehicleCarDataConverter:: Mode_onchange_read_proc(VehiclePropData &inValue , const uint32_t canid) {
    const int32_t inProperty_ID = inValue.getProp();
    StatusCode result = StatusCode::OK;
    switch (inProperty_ID) {
        case toInt(Aosp_VehicleProperty::FUEL_LEVEL_LOW):{
            const int32_t HMI_Warning_RefillWrn_R = inValue.getInt32Values()[0];//HMI_Warning_RefillWrn_R

            if ((3 == HMI_Warning_RefillWrn_R) || (6 == HMI_Warning_RefillWrn_R)){
                inValue.setInt32ValueAt(0U, 1);  //True
            }
            else if (HMI_Warning_RefillWrn_R < 8)
            {
                inValue.setInt32ValueAt(0U, 0);  //False
            }
            else{
                result = StatusCode::NOT_AVAILABLE;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::FUEL_DOOR_OPEN):{
            const int32_t HMI_Status_FLC_Rq = inValue.getInt32Values()[0];

            if (1 == HMI_Status_FLC_Rq){
                inValue.setInt32ValueAt(0U, 1);  //True
            }
            else{
                inValue.setInt32ValueAt(0U, 0);  //False
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::CURRENT_GEAR):{
            const int32_t  ShiftPos_D_Act = inValue.getInt32Values()[0];
            int32_t  Gear_level = 0;

            switch(ShiftPos_D_Act){
                // case 0:
                //    Gear_level = 0;
                //    break;
                case 1:
                    Gear_level = (int)VehicleGear::GEAR_1;
                    break;
                case 2:
                    Gear_level = (int)VehicleGear::GEAR_2;
                    break;
                case 3:
                    Gear_level = (int)VehicleGear::GEAR_3;
                    break;
                case 4:
                    Gear_level = (int)VehicleGear::GEAR_4;
                    break;
                case 5:
                    Gear_level = (int)VehicleGear::GEAR_5;
                    break;
                case 6:
                    Gear_level = (int)VehicleGear::GEAR_6;
                    break;
                case 7:
                    Gear_level = (int)VehicleGear::GEAR_7;
                    break;
                case 8:
                    Gear_level = (int)VehicleGear::GEAR_8;
                    break;
                case 9:
                    Gear_level = (int)VehicleGear::GEAR_9;
                    break;
                // case 10:
                //     Gear_level = 10;//keep last value
                //     break;
                case 11:
                    Gear_level = (int)VehicleGear::GEAR_NEUTRAL;
                    break;
                case 12:
                    Gear_level = (int)VehicleGear::GEAR_REVERSE;
                    break;
                case 13:
                    Gear_level = (int)VehicleGear::GEAR_PARK;
                    break;
                // case 14:
                //     Gear_level = (int)VehicleGear::GEAR_UNKNOWN;//keep last value
                //     break;
                default:
                    result = StatusCode::NOT_AVAILABLE;
                    break;
            }
            inValue.setInt32ValueAt(0U, Gear_level);
            break;
        }
        case toInt(Aosp_VehicleProperty::GEAR_SELECTION):{
            const int32_t  TransmChangeLeverPosition = inValue.getInt32Values()[0];
            int32_t  Gear_level = 0;

            switch(TransmChangeLeverPosition){
                // case 0:
                //     Gear_level = 0;
                //     break;
                case 1:
                    Gear_level = (int)VehicleGear::GEAR_PARK;
                    break;
                case 2:
                    Gear_level = (int)VehicleGear::GEAR_REVERSE;
                    break;
                case 3:
                    Gear_level = (int)VehicleGear::GEAR_NEUTRAL;
                    break;
                case 4:
                    Gear_level = (int)VehicleGear::GEAR_DRIVE;
                    break;
                // case 5:
                //     Gear_level = //M
                //     break;
                // case 6:
                //     Gear_level = //Reserve
                //     break;
                // case 7:
                //     Gear_level = //not used
                //     break;
                // case 14:
                //     Gear_level = //Initial
                //     break;
                // case 15:
                //     Gear_level = //Invalid
                //     break;
                default:
                    result = StatusCode::NOT_AVAILABLE;
                    break;
            }

            inValue.setInt32ValueAt(0U, Gear_level);
            break;
        }
        case toInt(Aosp_VehicleProperty::IGNITION_STATE):{
            const int32_t  PowerControlStatus = inValue.getInt32Values()[0];

            switch(PowerControlStatus){
                case 0: //OFF
                    inValue.setInt32ValueAt(0U, IG_STATUS_OFF);
                    break;
                case 1: //ACC
                    inValue.setInt32ValueAt(0U, IG_STATUS_ACC);
                    break;
                case 2: //ON
                    inValue.setInt32ValueAt(0U, IG_STATUS_ON);
                    break;
                case 3: //CRANK
                    inValue.setInt32ValueAt(0U, IG_STATUS_START);
                    break;
                default:
                    inValue.setInt32ValueAt(0U, IG_STATUS_UNDEFINED);
                    break;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::PARKING_BRAKE_ON):{
            const int32_t  PrkBrkActv_D_Actl = inValue.getInt32Values()[0];

            if(1 == PrkBrkActv_D_Actl){//ON
                inValue.setInt32ValueAt(0U, 1);//True
            }
            else if(0 == PrkBrkActv_D_Actl){ //OFF
                inValue.setInt32ValueAt(0U, 0); //Flase
            }else{
                result = StatusCode::NOT_AVAILABLE;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::PARKING_BRAKE_AUTO_APPLY):{
            int32_t  AutoHoldStdbyLamp_D_Rq = inValue.getInt32Values()[0] ;
            int32_t ret;

            if(1 == AutoHoldStdbyLamp_D_Rq){//ON
                inValue.setInt32ValueAt(0U, 1);
                ret = setbufferdata(inProperty_ID,1);
                if (ret == -1){
                result = StatusCode::NOT_AVAILABLE;
                }
            }
            else if(0 == AutoHoldStdbyLamp_D_Rq){ //OFF
                inValue.setInt32ValueAt(0U, 0);
                ret = setbufferdata(inProperty_ID,0);
                if (ret == -1){
                result = StatusCode::NOT_AVAILABLE;
                }
            }
            else if((2 == AutoHoldStdbyLamp_D_Rq) || (3 == AutoHoldStdbyLamp_D_Rq)){
                AutoHoldStdbyLamp_D_Rq = getbufferdata(inProperty_ID);
                if (AutoHoldStdbyLamp_D_Rq == -1){
                result = StatusCode::NOT_AVAILABLE;
                }
                inValue.setInt32ValueAt(0U, AutoHoldStdbyLamp_D_Rq);
            }
            else{
                result = StatusCode::NOT_AVAILABLE;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::DOOR_LOCK):{
            if(canid == DOOR_D_MESSAGE_FRAMEID){
                int32_t LockLinkSwDrv_D_Actl = inValue.getInt32Values()[0];
                if(LockLinkSwDrv_D_Actl == 0)
                {
                    LockLinkSwDrv_D_Actl = FALSE;
                }
                else if(LockLinkSwDrv_D_Actl == 2)
                {
                    LockLinkSwDrv_D_Actl = TRUE;
                }
                else
                {
                    result = StatusCode::NOT_AVAILABLE;
                }
                inValue.setInt32ValueAt(0U, LockLinkSwDrv_D_Actl);
            }
            else if(canid == DOOR_P_MESSAGE_FRAMEID){
                int32_t LockLinkSwPsngr_D_Actl = inValue.getInt32Values()[0];
                if(LockLinkSwPsngr_D_Actl == 0)
                {
                    LockLinkSwPsngr_D_Actl = TRUE;
                }else
                {
                    LockLinkSwPsngr_D_Actl = FALSE;
                }
                inValue.setInt32ValueAt(0U, LockLinkSwPsngr_D_Actl);
            }
            else{
                    result = StatusCode::NOT_AVAILABLE;
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::DOOR_POS):{
            // int32_t DrStatDrv_B_Actl = inValue.int32Values[0];//driver => FL
            // int32_t DrStatPsngr_B_Actl = inValue.int32Values[1];//Passenger => FR
            // int32_t DrStatRl_B_Actl = inValue.int32Values[2];//=> RL
            // int32_t DrStatRr_B_Actl = inValue.int32Values[3];//=> RR
            // int32_t DrStatTrnkLg_B_Actl = inValue.int32Values[4];//=>REAR
            // int32_t DrStatHood_B_Actl = inValue.int32Values[5];//=>Hood


            //do noting
            break;
        }
        case toInt(Aosp_VehicleProperty::VEHICLE_MAP_SERVICE):{
            inValue.setInt32ValueAt(0U, 0);
            break;
        }
        default:
            ACLOGE("Nothing to do ");
            result = StatusCode::NOT_AVAILABLE;
            break;
    }
    return result;
}
/***********************************************************************************
funtion name : Mode_continus_send_proc

set taget:
    RANGE_REMAINING

*************************************************************************************/
StatusCode OemVehicleCarDataConverter::Mode_continus_send_proc(VehiclePropValue &inValue) const {
    StatusCode result = StatusCode::OK;
    const int32_t inProperty_ID = inValue.prop;

    if(inProperty_ID == toInt(Aosp_VehicleProperty::RANGE_REMAINING)){
        const float range_remaining = inValue.value.floatValues[0];
        inValue.value.floatValues[0] = range_remaining/0.05F/1000.0F;
        result = StatusCode::OK;
    }else{
        ACLOGE("Nothing to do ");
        result = StatusCode::NOT_AVAILABLE;
    }

    return result;
}

/***********************************************************************************
funtion name : Mode_continus_read_proc

get target:
    FUEL_LEVEL
    RANGE_REMAINING
    ENV_OUTSIDE_TEMPERATURE
    PERF_VEHICLE_SPEED
    PERF_VEHICLE_SPEED_DISPLAY
    WHEEL_TICK
    PERF_STEERING_ANGLE

*************************************************************************************/
StatusCode OemVehicleCarDataConverter::Mode_continus_read_proc(VehiclePropData &inValue , const uint32_t canid) {
    int32_t inProperty_ID = inValue.getProp();
    StatusCode result = StatusCode::OK;

    switch (inProperty_ID) {
        case toInt(Aosp_VehicleProperty::FUEL_LEVEL): {
            int32_t fuel_capacity = 0;
            const float FuelSegement_D_Actl = inValue.getFloatValues()[0];
            fuel_capacity = getbufferdata(inProperty_ID);
            if (fuel_capacity == -1){
                result = StatusCode::NOT_AVAILABLE;
            }
            if(canid == WAGONEER_FUEL_FRAMEID){
                // Wagoneer: pass raw input value directly as result
                if(FuelSegement_D_Actl > 100.0F){
                    inValue.setFloatValueAt(0U, 0.0F);
                }else{
                    inValue.setFloatValueAt(0U, FuelSegement_D_Actl);
                }
                break;
            }
            if(FuelSegement_D_Actl > 200.0F){
                inValue.setFloatValueAt(0U, 0.0F);
            }else{
                const float temp_floatValues = static_cast<float>(fuel_capacity)* FuelSegement_D_Actl * 0.5F * 0.01F;
                inValue.setFloatValueAt(0U, temp_floatValues);
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::RANGE_REMAINING): {
            const int32_t RemDrvDist_D_Actl = static_cast<int32_t>(inValue.getFloatValues()[0]);
            const float temp_floatValues = static_cast<float>(RemDrvDist_D_Actl) * 0.05F * 1000.0F;
            inValue.setFloatValueAt(0U, temp_floatValues);
            break;
        }
        case toInt(Aosp_VehicleProperty::ENV_OUTSIDE_TEMPERATURE): {
            const float  AirAmb_Te_Actl = inValue.getFloatValues()[0];
            const float temp_floatValues = (AirAmb_Te_Actl * 0.25F) - 128.0F;
            inValue.setFloatValueAt(0U, temp_floatValues);
            break;
        }

        case toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED): {
            int32_t Veh_V_ActlBrk = static_cast<int32_t>(inValue.getFloatValues()[0]);//speed 0x98
            int32_t Reverselamp_B_Req = g_speed_direction;//direction 0x9F
            if(canid == WAGONEER_SPEED_FRAMEID){
                // Wagoneer: raw = km/h directly (1 unit = 1 km/h), no direction signal
                const float temp_floatValues = static_cast<float>(Veh_V_ActlBrk) ;
                inValue.setFloatValueAt(0U, temp_floatValues);
                break;
            }
            if(canid == WHEELDATA_2_MAC_FRAMEID){
                Reverselamp_B_Req = getbufferdata(inProperty_ID);
                //save new speed data
                (void)setbufferdata(SPEED,Veh_V_ActlBrk);
            }
            if(canid == CBCM_ILLUMSTATUS_FRAMEID){
                Veh_V_ActlBrk = getbufferdata(SPEED);
                //save new dirction data
                (void)setbufferdata(inProperty_ID,Reverselamp_B_Req);
            }
            if(Reverselamp_B_Req == 1){
                const float temp_floatValues = static_cast<float>(Veh_V_ActlBrk) * 10.0F / 3600.0F * (-1.0F);
                inValue.setFloatValueAt(0U, temp_floatValues);
            }
            else{
                const float temp_floatValues = static_cast<float>(Veh_V_ActlBrk) * 10.0F / 3600.0F;
                inValue.setFloatValueAt(0U, temp_floatValues);
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED_DISPLAY): {
            const int32_t Veh_V_ActlBrk = static_cast<int32_t>(inValue.getFloatValues()[0]); //speed 0x98
            const float temp_floatValues = static_cast<float>(Veh_V_ActlBrk) * 10.0F / 3600.0F;
            inValue.setFloatValueAt(0U, temp_floatValues);
            break;
        }
        case toInt(Aosp_VehicleProperty::WHEEL_TICK): {
            auto const processAndReset = [&]() -> StatusCode {
                std::vector<int32_t> wheel_tick_configArray;
                if (get_configArray(inProperty_ID, wheel_tick_configArray) != SUCCESS) {
                    return StatusCode::NOT_AVAILABLE;
                }
                for (int i = 0; i < 4; i++) {
                    if (wheel_tick_configArray[i+1] > 0) {
                        const float temp_wheel_ticks = s_accumulated_distance[i] / static_cast<float>(wheel_tick_configArray[i+1]);
                        s_wheel_ticks[i] = static_cast<int64_t>(temp_wheel_ticks);
                    }
                }
                inValue.setInt64ValueAt(0U, static_cast<int64_t>(getbufferdata(inProperty_ID)));
                inValue.setInt64ValueAt(1U, s_wheel_ticks[0]); // FL
                inValue.setInt64ValueAt(2U, s_wheel_ticks[1]); // FR
                inValue.setInt64ValueAt(3U, s_wheel_ticks[2]); // RR
                inValue.setInt64ValueAt(4U, s_wheel_ticks[3]); // RL
                s_sample_count = 0U;
                return StatusCode::OK;
            };

            if (canid == WHEELSPEED_FRAMEID) {
                const int64_t can_FL = inValue.getInt64Values()[1];
                const int64_t can_FR = inValue.getInt64Values()[2];
                const int64_t can_RR = inValue.getInt64Values()[3];
                const int64_t can_RL = inValue.getInt64Values()[4];

                const auto can_to_speed = [](const int64_t can_val) -> float {
                    const bool is_can_val_range = (can_val >= 0) && (can_val <= 40000);
                    return is_can_val_range ? std::abs((static_cast<float>(can_val) * 0.01F - 100.0F)) : 0.0F;
                };

                const auto calc_distance = [](const float speed_kmh) -> float {
                    return speed_kmh * (1000.0F / 60.0F / 60.0F) * (CAN_RX_PERIOD / 1000.0F) * 1000000.0F;
                };

                const auto get_car_direction = [this]() -> float {
                    return (getbufferdata(toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED)) == 1) ? -1.0F : 1.0F;
                };

                const float fl_dist = calc_distance(can_to_speed(can_FL)) * get_car_direction();
                const float fr_dist = calc_distance(can_to_speed(can_FR)) * get_car_direction();
                const float rr_dist = calc_distance(can_to_speed(can_RR)) * get_car_direction();
                const float rl_dist = calc_distance(can_to_speed(can_RL)) * get_car_direction();

                s_accumulated_distance[0] += fl_dist;
                s_accumulated_distance[1] += fr_dist;
                s_accumulated_distance[2] += rr_dist;
                s_accumulated_distance[3] += rl_dist;
                s_sample_count++;
                if (s_sample_count < static_cast<uint32_t>(1000.0F / CAN_RX_PERIOD)) {
                    result = StatusCode::NOT_AVAILABLE;
                } else {
                    result = processAndReset();
                }
            }
            else if (canid == HMI_Request_BRAKE_FRAMEID) {
                const int64_t current_hmi_warning = inValue.getInt64Values()[0];
                int32_t resetcount = getbufferdata(inProperty_ID);
                static int64_t s_last_hmi_warning = -1;

                if ((s_last_hmi_warning == 2) && (current_hmi_warning != 2)) {
                    (void)memset(s_accumulated_distance, 0, sizeof(s_accumulated_distance));
                    (void)memset(s_wheel_ticks, 0, sizeof(s_wheel_ticks));
                    s_last_hmi_warning = current_hmi_warning;
                    resetcount++;
                    (void)setbufferdata(inProperty_ID, resetcount);
                    result = processAndReset();
                } else {
                    inValue.setInt64ValueAt(0U, static_cast<int64_t>(resetcount));
                    inValue.setInt64ValueAt(1U, s_wheel_ticks[0]); // FL
                    inValue.setInt64ValueAt(2U, s_wheel_ticks[1]); // FR
                    inValue.setInt64ValueAt(3U, s_wheel_ticks[2]); // RR
                    inValue.setInt64ValueAt(4U, s_wheel_ticks[3]); // RL
                    s_last_hmi_warning = current_hmi_warning;
                    result = StatusCode::OK;
                }
            }
            else {
                //do nothing
            }
            break;
        }
        case toInt(Aosp_VehicleProperty::PERF_STEERING_ANGLE): {
            const float SteWhlComp_An_Est = inValue.getFloatValues()[0];
            const float temp_floatValues = 1600.0F - SteWhlComp_An_Est * 0.1F;
            inValue.setFloatValueAt(0U, temp_floatValues);
            if (SteWhlComp_An_Est > 32765.F) {
                result = StatusCode::NOT_AVAILABLE;
            }
            break;
        }
        default:
            result = StatusCode::NOT_AVAILABLE;
            break;
    }
    return result;
}

int32_t OemVehicleCarDataConverter::getbufferdata(const int32_t Property_ID) const{
    if (Property_ID == toInt(Aosp_VehicleProperty::PARKING_BRAKE_AUTO_APPLY)){
        return g_parkingbreak_value;
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::FUEL_LEVEL)){
        return static_cast<int32_t>(g_fuel_capacity);
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED)){
        return g_car_direction;
    }
    else if (Property_ID == SPEED){
        return g_car_speed;
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::TIRE_PRESSURE_DISPLAY_UNITS)){
        return g_pressure;
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::WHEEL_TICK)){
        return g_wheel_tick;
    }
    else{
        return -1;
    }
}

int32_t OemVehicleCarDataConverter::setbufferdata(const int32_t Property_ID, const int32_t value){

    if (Property_ID == toInt(Aosp_VehicleProperty::PARKING_BRAKE_AUTO_APPLY)){
        g_parkingbreak_value = value;
        return 0;
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::PERF_VEHICLE_SPEED)){
        g_car_direction = value;
        return 0;
    }
    else if (Property_ID == SPEED){
        //ACLOGD("set speed value = %d",value);
        g_car_speed = value;
        //ACLOGD("set speed value SUCCEED= %d",getbufferdata(SPEED));
        return 0;
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::TIRE_PRESSURE_DISPLAY_UNITS)){
        g_pressure = value;
        return 0;
    }
    else if (Property_ID == toInt(Aosp_VehicleProperty::WHEEL_TICK)){
        g_wheel_tick = value;
        return 0;
    }
    else{
        return -1;
    }
}



}  // Car
}  // impl
}  // namespace V1_0
}  // namespace vehicle
}  // namespace automotive
}  // namespace hardware
}  // namespace panasonic
}  // namespace vendor