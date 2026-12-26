#include "type2control.h"

#include "sdio/sdio.h"
#include "../include/settingsadapter.h"
#include "../include/t2_config.h"
#include "../include/configuration.h"

type2control::type2control()
{
    // read separately: a missing setting must not stop the other from being read
    try{
        settingsAdapter::read_string(temp_comp_,CFG_SYS_TEMP_COMP);
    }catch(...){}
    try{
        settingsAdapter::read_bool(sys_t2_enable_, CFG_T2_ENABLE_SYSTEM);
    }catch(...){}
}

void type2control::load_output_settings()
{
    if(sys_t2_enable_){ // configure output

        unsigned int sysconfig = CSDIO::instance_.get_system_configuration();

        try{
            unsigned int valId;
            settingsAdapter::read_uint(valId, CFG_T2_OUT_FEEDWATER_PUMP);
            if(sysconfig & (1<<EXTERNAL24V_EN)){
                set_type2_output(type2_OutId::FEEDWATER_PRESSURE_PUMP,valId);
            }else{
                set_type2_output(type2_OutId::FEEDWATER_PRESSURE_PUMP,MAX_DO);
            }
            settingsAdapter::read_uint(valId, CFG_T2_OUT_FEEDWATER_VALVE);
            set_type2_output(type2_OutId::FEEDWATER_VALVE,valId);
            settingsAdapter::read_uint(valId, CFG_T2_OUT_RINSING_VALVE);
            set_type2_output(type2_OutId::RINSING_VALVE,valId);
            settingsAdapter::read_uint(valId, CFG_T2_OUT_DIVERSION_VALVE);
            set_type2_output(type2_OutId::DIVERSION_VALVE,valId);
            settingsAdapter::read_uint(valId, CFG_T2_OUT_PERMIATE_VALVE);
            set_type2_output(type2_OutId::PERMIAT_VALVE,valId);
            settingsAdapter::read_uint(valId, CFG_T2_OUT_EDI_VALVE);
            set_type2_output(type2_OutId::EDI,valId);
            settingsAdapter::read_uint(valId, CFG_T2_RECIRCULATION_PUMP);
            set_type2_output(type2_OutId::RECIRCULATION_PUMP,valId);
            settingsAdapter::read_uint(valId, CFG_T2_RECIRCULATION_VALVE);
            set_type2_output(type2_OutId::RECIRCULATION_VALVE,valId);
        }catch(...){}

        try{
            unsigned int valId, value;
            settingsAdapter::read_uint(valId, CFG_T2_OUT_RO_PUMP_VARY);
            set_type2_variable_output(type2_VariableOutId::RO_PUMP,valId, RO_PUMP_FULL_SPEED); // on/off only


            settingsAdapter::read_uint(valId, CFG_T2_OUT_EDI_CURRENT_VARY);
            settingsAdapter::read_uint(value, CFG_T2_OUT_EDI_CURRENT_PERCENT);
            if(sysconfig & (1<<EDIPRESENT_EN)){
                set_type2_variable_output(type2_VariableOutId::EDI_CURRENT,valId, value);
            }else{
                set_type2_variable_output(type2_VariableOutId::EDI_CURRENT,MAX_AO, 0);
            }
        }catch(...){}
    }
}

void type2control::load_input_settings()
{
    if(sys_t2_enable_){ // configure output

        unsigned int sysconfig = CSDIO::instance_.get_system_configuration();

        try{
            unsigned int inId;
            settingsAdapter::read_uint(inId, CFG_T2_IN_FEEDWATER_PRESSURE_SW);
            if(sysconfig & ( 1<< FEEDWATERSENCE_EN)){
                set_type2_input(type2_InputId::PRESSURE_SENSOR, inId);
            }else{
                set_type2_input(type2_InputId::PRESSURE_SENSOR, MAX_DI);
            }
        }catch(...){}

        try{
            unsigned int flowmeterID;
            settingsAdapter::read_uint(flowmeterID, CFG_T2_ENABLE_FLOWMETER);

            if(flowmeterID < MAX_FLOW){
                if(sysconfig & ( 1<< FLOWMETER_EN)){
                    CSDIO::instance_.enable_flow_measurement(flowmeterID,control::CONTROL_ON);
                    set_type2_input(type2_InputId::FLOW_METER_INPUT, flowmeterID);
                }else{
                    CSDIO::instance_.enable_flow_measurement(flowmeterID,control::CONTROL_OFF);
                    set_type2_input(type2_InputId::FLOW_METER_INPUT, MAX_FLOW);
                }
            }else{
                CSDIO::instance_.enable_flow_measurement(flowmeterID,control::CONTROL_OFF);
            }
        }catch(...){}

        try{
            unsigned int pressureSensorID;
            settingsAdapter::read_uint(pressureSensorID, CFG_T2_ENABLE_PRESSURE_SENSOR);

            if(pressureSensorID < MAX_PRESSURE_SENCE){
                if(sysconfig & ( 1<< PRESSURESENSE_EN)){
                    CSDIO::instance_.enable_pressure_sensor(pressureSensorID,control::CONTROL_ON);
                    set_type2_input(type2_InputId::PRESSURE_METER_INPUT, pressureSensorID);
                }else{
                    CSDIO::instance_.enable_pressure_sensor(pressureSensorID,control::CONTROL_OFF);
                    set_type2_input(type2_InputId::PRESSURE_METER_INPUT, MAX_PRESSURE_SENCE);
                }
            }else{
                CSDIO::instance_.enable_pressure_sensor(pressureSensorID,control::CONTROL_OFF);
            }
        }catch(...){}
    }
}

void type2control::load_timing()
{
    if(sys_t2_enable_){ // configure timing
        try{
            unsigned int valTime;
            settingsAdapter::read_uint(valTime, CFG_T2_RINSING_VALVE_ON_TIME);
            set_type2_timings(type2_timing::RINSING_VALVE_ON_TIME,valTime);
            settingsAdapter::read_uint(valTime, CFG_T2_DIVERSION_VALVE_ON_TIME);
            set_type2_timings(type2_timing::DIVERSION_VALVE_ON_TIME,valTime);
            settingsAdapter::read_uint(valTime, CFG_T2_DIVERSION_VALVE_OFF_TIME);
            set_type2_timings(type2_timing::DIVERSION_VALVE_OFF_TIME,valTime);
            settingsAdapter::read_uint(valTime, CFG_T2_PRESSURE_BUILD_TIME);
            set_type2_timings(type2_timing::PRESSURE_BUILD_TIME,valTime);
            settingsAdapter::read_uint(valTime, CFG_T2_RECIRCULATION_ON_TIME);
            set_type2_timings(type2_timing::RECIRCULATION_ON_TIME,valTime);
            settingsAdapter::read_uint(valTime, CFG_T2_RECIRCULATION_OFF_TIME);
            set_type2_timings(type2_timing::RECIRCULATION_OFF_TIME,valTime);
        }catch(std::exception&){}

        try{
            unsigned int valPressure;
            settingsAdapter::read_uint(valPressure, CFG_T2_PRESSURE_MIN);
            set_type2_timings(type2_timing::PRESSURE_MINIMUM,valPressure);
            settingsAdapter::read_uint(valPressure, CFG_T2_PRESSURE_MAX);
            set_type2_timings(type2_timing::PRESSURE_MAXIMUM,valPressure);
            settingsAdapter::read_uint(valPressure, CFG_T2_PRESSURE_SAFE_SYSTEM_OFF);
            set_type2_timings(type2_timing::PRESSURE_SAFE_TO_OFF,valPressure);
        }catch(std::exception&){}

    }
}

void type2control::load_conductivity_settings()
{
    try{
        unsigned int cellID;
        unsigned int sysconfig = CSDIO::instance_.get_system_configuration();

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_FEED_WATER);
        CSDIO::instance_.enable_cell_measurement(cellID, control::CONTROL_ON);
        if(sysconfig & (1<<FEEDWATERCOND_EN)){
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_OFF);
        }

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_REV_OSM);
        CSDIO::instance_.enable_cell_measurement(cellID, control::CONTROL_ON);
        if(sysconfig & (1<<ROWATERCOND_EN)){
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_OFF);
        }

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_TYPE_2);
        CSDIO::instance_.enable_cell_measurement(cellID, control::CONTROL_ON);
        if(sysconfig & (1<<TYPEIICOND_EN)){
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_OFF);
        }

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_TANK);
        CSDIO::instance_.enable_cell_measurement(cellID, control::CONTROL_ON);
        if(sysconfig & (1<<TANKCOND_EN)){
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_dispaly_cell_data(cellID, control::CONTROL_OFF);
        }

    }catch(...){}
}

void type2control::set_temperature_comp(std::string stat)
{
    temp_comp_ = stat;
    try{
        unsigned int cellID;

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_FEED_WATER);
        if(temp_comp_=="ON"){
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_OFF);
        }

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_REV_OSM);
        if(temp_comp_=="ON"){
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_OFF);
        }

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_TYPE_2);
        if(temp_comp_=="ON"){
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_OFF);
        }

        settingsAdapter::read_uint(cellID, CFG_SYS_CELL_ENABLE_TANK);
        if(temp_comp_=="ON"){
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_cell_temperature_comp(cellID, control::CONTROL_OFF);
        }

    }catch(...){}

}
void type2control::set_type2_system()
{
    if(sys_t2_enable_){
        CSDIO::instance_.io_device_ << ENABLE_T2_PRODUCTION;
    }else{
        CSDIO::instance_.io_device_ << DISABLE_T2_PRODUCTION;
    }
}

void type2control::enable_recirculation(std::string stat)
{
    recirculation_ = stat;
    if(stat=="ON"){
        CSDIO::instance_.io_device_ << ENABLE_T2_RECIRCULATION;
    }else{
        CSDIO::instance_.io_device_ << DISABLE_T2_RECIRCULATION;
    }
}

void type2control::set_productionMode(control mode)
{
    if(mode == control::CONTROL_ON){
        CSDIO::instance_.io_device_ << START_PRODUCTION;
    }else if(mode == control::CONTROL_OFF){
        CSDIO::instance_.io_device_ << PRODUCTION_STANDBY;
    }else if(mode == control::CONTROL_RINSING_ON){
        CSDIO::instance_.io_device_ << START_RINSING;
    }else if(mode == control::CONTROL_RINSING_OFF){
        CSDIO::instance_.io_device_ << STOP_RINSING;
    }else if(mode == control::CONTROL_SERV_RUN_ON){
        CSDIO::instance_.io_device_ << START_SERVE_RUN;
    }else if(mode == control::CONTROL_SERV_RUN_OFF){
        CSDIO::instance_.io_device_ << STOP_SERV_RUN;
    }
}

void type2control::set_type2_output(type2_OutId select, unsigned int doID)
{
    char temp[25];
    std::string pkt;

    if(select == type2_OutId::FEEDWATER_PRESSURE_PUMP){
        pkt = FEEDWATER_PRESSURE_PUMP_ID;
    }else if(select == type2_OutId::FEEDWATER_VALVE){
        pkt = FEEDWATER_VALVE_ID;
    }else if(select == type2_OutId::RINSING_VALVE){
        pkt = RINSING_VALVE_ID;
    }else if(select == type2_OutId::DIVERSION_VALVE){
        pkt = DIVERSION_VALVE_ID;
    }else if(select == type2_OutId::PERMIAT_VALVE){
        pkt = PERMIAT_VALVE_ID;
    }else if(select == type2_OutId::EDI){
        pkt = EDI_ID;
    }else if(select == type2_OutId::RECIRCULATION_PUMP){
        pkt = RECIRCULATION_PUMP_ID;
    }else if(select == type2_OutId::RECIRCULATION_VALVE){
        pkt = RECIRCULATION_VALVE_ID;
    }

    std::sprintf(temp, "%02x>", doID);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void type2control::set_type2_variable_output(type2_VariableOutId select, unsigned int doID, unsigned int value)
{
    char temp[25];
    std::string pkt;
    if(select == type2_VariableOutId::RO_PUMP){
        pkt = RO_PUMP_ID;
    }else if(select == type2_VariableOutId::EDI_CURRENT){
        pkt = EDI_CURRENT_ID;
    }

    std::sprintf(temp, "%02x", doID);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    std::sprintf(temp, "%04x>", value);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    CSDIO::instance_.io_device_ << pkt.c_str();

}

void type2control::set_type2_input(type2_InputId select, unsigned int diID)
{
    char temp[25];
    std::string pkt;

    if(select == type2_InputId::PRESSURE_SENSOR){
        pkt = FEEDWATER_PRESSURE_SENSOR_ID;
    }else if(select == type2_InputId::FLOW_METER_INPUT){
        pkt = FEEDWATER_FLOWMETER_ID;
    }else if(select == type2_InputId::PRESSURE_METER_INPUT){
        pkt = PRESSURE_SENSOR_INPUT_ID;
    }

    std::sprintf(temp, "%02x>", diID);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void type2control::set_type2_timings(type2_timing select, unsigned int value)
{
    char temp[25];
    std::string pkt;

    if(select == type2_timing::RINSING_VALVE_ON_TIME){
        pkt = RINSING_VALVE_ON_TIME_ID;
    }else if(select == type2_timing::DIVERSION_VALVE_ON_TIME){
        pkt = DIVERSION_VALVE_ON_TIME_ID;
    }else if(select == type2_timing::DIVERSION_VALVE_OFF_TIME){
        pkt = DIVERSION_VALVE_OFF_TIME_ID;
    }else if(select == type2_timing::PRESSURE_BUILD_TIME){
        pkt = PRESSURE_BUILD_TIME_ID;
    }else if(select == type2_timing::RECIRCULATION_ON_TIME){
        pkt = RECIRCULATION_ON_TIME_ID;
    }else if(select == type2_timing::RECIRCULATION_OFF_TIME){
        pkt = RECIRCULATION_OFF_TIME_ID;
    }else if(select == type2_timing::PRESSURE_MINIMUM){
        pkt = PRESSUER_MINIMUM_BAR_ID;
    }else if(select == type2_timing::PRESSURE_MAXIMUM){
        pkt = PRESSUER_MAXIMUM_BAR_ID;
    }else if(select == type2_timing::PRESSURE_SAFE_TO_OFF){
        pkt = PRESSUER_SAFE_OFF_BAR_ID;
    }

    std::sprintf(temp, "%05x>", value);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    CSDIO::instance_.io_device_ << pkt.c_str();
}

void type2control::load_type_2_config()
{
    set_type2_system();
    load_output_settings();
    load_input_settings();
    load_timing();

    load_conductivity_settings();
    set_temperature_comp(temp_comp_);
    if(!recirculation_.empty()){enable_recirculation(recirculation_);}
}
