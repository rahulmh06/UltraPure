#include "level_control.h"

#include "../include/level_config.h"
#include "../include/settingsadapter.h"
#include "sdio/sdio.h"

level_control::level_control() {
    try{
        settingsAdapter::read_bool(level_eneable_, CFG_LEVEL_ENABLE);
    }catch(...){}
}

void level_control::load_level_config()
{
    // enable system
    if(level_eneable_){
        enable_level_measurement(0,control::CONTROL_ON);
    }else{
        enable_level_measurement(0,control::CONTROL_OFF);
    }

    // load calibration
    if(level_eneable_){
        load_level_calibration();
        load_level_setpoints();
    }

}

void level_control::enable_level_measurement(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = LEVEL_ENABLE;
        pkt += temp;
    } else {
        pkt = LEVEL_DISABLE;
        pkt += temp;
    }

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void level_control::load_level_calibration()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_EMPTY);
        calibrate_level("empty", val);
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_FULL);
        calibrate_level("full", val);
    }catch(std::exception&){}
}

void level_control::load_level_setpoints()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MIN);
        calibrate_level("min", val);

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MAX);
        calibrate_level("max", val);

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_START);
        calibrate_level("start", val);

        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_LITERS);
        calibrate_level("liters", val);

    }catch(std::exception&){}
}

void level_control::calibrate_level(std::string calLvl, unsigned int val)
{
    if(calLvl== "min"){
        calibrate_level_min(val*10);
    }else if(calLvl== "max"){
        calibrate_level_max(val*10);
    }else if(calLvl== "start"){
        calibrate_level_start(val*10);
    }else if(calLvl== "liters"){
        calibrate_level_liters(val*10);
    }else if(calLvl== "empty"){
        calibrate_level_empty(val);
    }else if(calLvl== "full"){
        calibrate_level_full(val);
    }
}

void level_control::calibrate_level_full(unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = LEVEL_CAL_FULL;

    std::sprintf(temp, "%04x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt +=temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}
void level_control::calibrate_level_empty(unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = LEVEL_CAL_EMPTY;

    std::sprintf(temp, "%04x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt +=temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void level_control::calibrate_level_min(unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = LEVEL_CAL_MIN;

    std::sprintf(temp, "%04x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt +=temp;

    CSDIO::instance_.io_device_ << pkt.c_str();

}

void level_control::calibrate_level_max(unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = LEVEL_CAL_MAX;

    std::sprintf(temp, "%04x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt +=temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void level_control::calibrate_level_start(unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = LEVEL_CAL_START;

    std::sprintf(temp, "%04x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt +=temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void level_control::calibrate_level_liters(unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = LEVEL_CAL_LITERS;

    std::sprintf(temp, "%04x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt +=temp;

    CSDIO::instance_.io_device_ << pkt.c_str();

}

