#include "type1control.h"

#include "sdio/sdio.h"
#include "sdio/commands.h"

#include "../include/settingsadapter.h"
#include "../include/t1_config.h"

void type1control::load_output_settings()
{
    try{
        unsigned int value;
        settingsAdapter::read_uint(value, CFG_T1_OUT_FEEDWATER_PUMP);
        CSDIO::instance_.enable_digital_output(value, control::CONTROL_ON);
        CSDIO::instance_.set_digital_output(value, control::CONTROL_ON);
        // std::this_thread::sleep_for(std::chrono::milliseconds(20));

        settingsAdapter::read_uint(value, CFG_T1_OUT_FEEDWATER_VALVE);
        CSDIO::instance_.enable_digital_output(value, control::CONTROL_ON);
        CSDIO::instance_.set_digital_output(value, control::CONTROL_ON);
        // std::this_thread::sleep_for(std::chrono::milliseconds(20));

        settingsAdapter::read_uint(value, CFG_T1_OUT_ULTRA_PURE_PUMP);
        CSDIO::instance_.enable_digital_output(value, control::CONTROL_ON);
        CSDIO::instance_.set_digital_output(value, control::CONTROL_ON);
        // std::this_thread::sleep_for(std::chrono::milliseconds(20));

        settingsAdapter::read_uint(value, CFG_T1_OUT_RINSING_VALVE);
        CSDIO::instance_.enable_digital_output(value, control::CONTROL_ON);
        CSDIO::instance_.set_digital_output(value, control::CONTROL_ON);
        // std::this_thread::sleep_for(std::chrono::milliseconds(20));

        settingsAdapter::read_uint(value, CFG_T1_OUT_PERMIATE_VALVE);
        CSDIO::instance_.enable_digital_output(value, control::CONTROL_ON);
        CSDIO::instance_.set_digital_output(value, control::CONTROL_ON);
        // std::this_thread::sleep_for(std::chrono::milliseconds(20));

    }catch(...){}
}

void type1control::load_uv_settings()
{
    unsigned int value;
    settingsAdapter::read_uint(value, CFG_T1_OUT_UV_LIGHT_VALVE);
    CSDIO::instance_.enable_digital_output(value, control::CONTROL_ON);
    CSDIO::instance_.set_digital_output(value, control::CONTROL_ON);
    // std::this_thread::sleep_for(std::chrono::milliseconds(20));

    // std::this_thread::sleep_for(std::chrono::milliseconds(20));
    settingsAdapter::read_uint(value, CFG_T1_OUT_UV_LIGHT_FEEDBACK);
    CSDIO::instance_.enable_uvfb_detection(value, control::CONTROL_ON);
    // std::this_thread::sleep_for(std::chrono::milliseconds(20));
}


void type1control::load_conductivity_settings()
{
    try{
        unsigned int cellID;

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_POINT_OF_USE);
        CSDIO::instance_.enable_cell_measurement(cellID, control::CONTROL_ON);
        CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_ON);
        CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_ON);
        // std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }catch(...){}
}

void type1control::load_type_1_config()
{
    load_output_settings();
    load_uv_settings();
    // load_conductivity_settings();
}
