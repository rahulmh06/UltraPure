#include "sdio.h"

#include <QApplication>
#include <QObject>

#include "../include/configuration.h"
#include "commands.h"
#include "../include/SDIO/io_settings.h"
#include "../include/log/log.h"

#include "../include/settingsadapter.h"

#include <QDebug>

#define TO_STRING(str) # str
#define TO_STRING_(str) TO_STRING(str)

CSDIO CSDIO::instance_;

CSDIO::CSDIO()
{
    try {
        //log file initialization
        std::string log_file_name,fname;
        std::string curr_app_name = TO_STRING_(APP_NAME);
        std::string curr_app_version = TO_STRING_(APP_VERSION);

        QDateTime dateTime = dateTime.currentDateTime();
        log_file_name = dateTime.toString("yyyy-MM-dd HHmmss").toStdString();
        log_file_name += ".log";
        fname = CFG_LOG_PATH + curr_app_name+"_" +log_file_name;
        qDebug() << "path: " << fname.c_str();
        FILE *pFile = fopen(fname.c_str(), "a");
        Output2FILE::Stream() = pFile;
        FILE_LOG(TLogLevel::logINFO) << "Application \'"<< curr_app_name << "\'( Ver: '" << curr_app_version << "') started.";

    } catch (std::exception&) {}
}

CSDIO::~CSDIO()
{
}

void CSDIO::ini()
{
    io_device_.on_read = std::bind(&CSDIO::on_com_read, this, std::placeholders::_1);
    io_device_.on_error = std::bind(&CSDIO::on_com_error, this, std::placeholders::_1);
    io_device_.on_link_lost = [this]{
        on_com_event(IOSysControl::IO_EVENT::EVENT_LINK_LOST, "");
    };
    io_device_.on_link_restored = [this]{
        state_=true;
        on_com_event(IOSysControl::IO_EVENT::EVENT_CONNECTED, "Card connected again");
        on_com_event(IOSysControl::IO_EVENT::EVENT_LINK_RESTORED, "");
    };

    try{
        settingsAdapter::read_uint(baud_rate_, CFG_IO_DEF_SETTINGS_BAUD_RATE);
    }catch(std::exception&){
        baud_rate_=19200;
    }
    try{
        settingsAdapter::read_string(com_port_, CFG_IO_DEF_SETTINGS_PORT_ID);
    }catch(std::exception&){
        com_port_="COM1";
    }
    io_device_.init(com_port_, baud_rate_);
    on_com_event(IOSysControl::IO_EVENT::EVENT_CONNECTED, "Serial port connected");
    state_=true;

    load_io_settings();
}

void CSDIO::fini()
{
    io_device_.fini();
}

void CSDIO::load_system_configuration()
{
    std::map<std::string, std::string>mname_map;
    std::string m_name;
    system_config_ = 0xFFFFFFF;

    try{
        settingsAdapter::read_string(m_name,CFG_SYS_SYSTEM_NAME);
        settingsAdapter::read_map(mname_map,CFG_SYS_SYSTEM_NAME_MAP);
        system_config_ = std::stoi(mname_map[m_name]);
    }catch(...){}
}

void CSDIO::load_io_settings()
{
    load_system_configuration();
    set_all_output_lo();
    configure_system_output();
    configure_system_variable_output();
    configure_cell_constant();
    configure_flowmeter_pulses();
    // // test_output_hi();

    //load type 2 config
    tp2_.load_type_2_config();

    //load level measurement
    level_.load_level_config();

    // //load type 1 config
    // tp1_.load_type_1_config();

    // leak detector
    lkdtr_.load_leak_detector();

}

void CSDIO::get_sys_info(std::string query)
{
    if(query == "VH"){
        sysinfo_.getHardwareVersion();
    }else if(query == "VS"){
        sysinfo_.getSoftwareVersion();
    }else if(query == "VM"){
        sysinfo_.getModelNumber();
    } else if(query == "VN"){
        sysinfo_.getSerialNumber();
    }else{
        // "query not implemented";
    }
}

void CSDIO::set_sys_info(std::string infoType, std::string info)
{

}

void CSDIO::get_port_list(std::string &portList)
{
    portList.clear();
    std::vector<std::string> ports = io_device_.get_port_list();
    for(auto &port : ports){
        portList.append(port +"\r");
    }
}

void CSDIO::enable_leak_detection(LEAKDETECTOR_Id id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);

    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = LEAK_ON;
        pkt += temp;
    } else {
        pkt = LEAK_OFF;
        pkt += temp;
    }

    io_device_ << pkt.c_str();
}

void CSDIO::ack_leak_alarm(unsigned int id)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt = LEAK_RESET;
    pkt += temp;

    io_device_ << pkt.c_str();
}

void CSDIO::enable_digital_output(unsigned int id, control value)
{
    if(id<MAX_DO){

        char temp[25];
        std::string pkt;

        std::sprintf(temp, "%02x>", id);
        for(int i=0;i<strlen(temp);i++){
            temp[i] = toupper(temp[i]);
        }

        if (value == control::CONTROL_ON) {
            pkt = DO_ENABLE;
            pkt += temp;
        } else {
            pkt = DO_DISABLE;
            pkt += temp;
        }

        io_device_ << pkt.c_str();
    }
}

void CSDIO::enable_variable_output(unsigned int id, control value)
{
    if(id<MAX_AO){

        char temp[25];
        std::string pkt;

        std::sprintf(temp, "%02x>", id);
        for(int i=0;i<strlen(temp);i++){
            temp[i] = toupper(temp[i]);
        }

        if (value == control::CONTROL_ON) {
            pkt = AO_ENABLE;
            pkt += temp;
        } else {
            pkt = AO_DISABLE;
            pkt += temp;
        }

        io_device_ << pkt.c_str();
    }
}

void CSDIO::set_digital_output(unsigned int id, control value)
{
    if(id<MAX_DO){
        char temp[25];
        std::string pkt;

        std::sprintf(temp, "%02x>", id);
        for(int i=0;i<strlen(temp);i++){
            temp[i] = toupper(temp[i]);
        }
        if (value == control::CONTROL_ON) {
            pkt = DO_ON;
            pkt += temp;
        } else {
            pkt = DO_OFF;
            pkt += temp;
        }

        io_device_ << pkt.c_str();
    }
}

void CSDIO::enable_uvfb_detection(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = UVFB_ENABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    } else {
        pkt = UVFB_DISABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    }

    io_device_ << pkt.c_str();

}

void CSDIO::enable_temp_comp(std::string stat)
{
    tp2_.set_temperature_comp(stat);
    // also set for type1
}

void CSDIO::ack_uvfb_alarm(unsigned int id)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt = UVFB_RESET;
    pkt += temp;
    //    io_device_ << pkt.c_str();

    io_device_ << pkt.c_str();
}

void CSDIO::enable_pressure_sensor(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = PRESSURE_SENSOR_INPUT_ENABLE;
        pkt += temp;
    } else {
        pkt = PRESSURE_SENSOR_INPUT_DISABLE;
        pkt += temp;
    }

    io_device_ << pkt.c_str();
}

void CSDIO::enable_flow_measurement(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = FLOWMETER_ENABLE;
        pkt += temp;
    } else {
        pkt = FLOWMETER_DISABLE;
        pkt += temp;
    }

    io_device_ << pkt.c_str();
}

void CSDIO::enable_cell_measurement(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = CELL_ENABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    } else {
        pkt = CELL_DISABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    }

    io_device_ << pkt.c_str();

}

void CSDIO::enable_cell_temperature_comp(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = CELL_TEMP_COMP_ENABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    } else {
        pkt = CELL_TEMP_COMP_DISABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    }

    io_device_ << pkt.c_str();

}

void CSDIO::enable_dispaly_cell_data(unsigned int id, control value)
{
    char temp[25];
    std::string pkt;

    std::sprintf(temp, "%02x>", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }

    if (value == control::CONTROL_ON) {
        pkt = CELL_DISPLAY_ENABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    } else {
        pkt = CELL_DISPLAY_DISABLE;
        pkt += temp;
        //        io_device_ << pkt.c_str();
    }

    io_device_ << pkt.c_str();
}



void CSDIO::calibrate_underflow_pulses(unsigned int id, unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = UNDER_FLOW_PULSES;

    std::sprintf(temp, "%02X", id); // the card reads capital letters only
    pkt += temp;
    pkt += "|";
    std::sprintf(temp, "%05x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();
}

void CSDIO::calibrate_overflow_pulses(unsigned int id, unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = OVER_FLOW_PULSES;

    std::sprintf(temp, "%02X", id); // the card reads capital letters only
    pkt += temp;
    pkt += "|";
    std::sprintf(temp, "%05x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();
}

void CSDIO::calibrate_cell_constant(unsigned int id, unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = CELL_CAL_CONST;

    std::sprintf(temp, "%02X", id); // the card reads capital letters only
    pkt += temp;
    pkt += "|";
    std::sprintf(temp, "%05x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();
}

void CSDIO::set_cell_referance_resistor(unsigned int id, unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = CELL_REFERANCE_RESISTOR;

    std::sprintf(temp, "%01x", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    std::sprintf(temp, "%05x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();

}

void CSDIO::set_temperature_referance_resistor(unsigned int id, unsigned int val)
{
    char temp[25];
    std::string pkt;

    pkt = TEMPERATURE_REFERANCE_RESISTOR;

    std::sprintf(temp, "%01x", id);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    std::sprintf(temp, "%05x>", val);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();
}



// void CSDIO::set_type2_system(control mode)
// {
//     if(mode == control::CONTROL_ON){
//         io_device_ << ENABLE_T2_PRODUCTION;
//     }else{
//         io_device_ << DISABLE_T2_PRODUCTION;
//     }
// }

// void CSDIO::set_productionMode(control mode)
// {
//     if(mode == control::CONTROL_ON){
//         io_device_ << START_PRODUCTION;
//     }else{
//         io_device_ << PRODUCTION_STANDBY;
//     }
// }

//     std::sprintf(temp, "%02x>", doID);
//     for(int i=0;i<strlen(temp);i++){
//         temp[i] = toupper(temp[i]);
//     }
//     pkt += temp;

//     io_device_ << pkt.c_str();
// }

// void CSDIO::set_type2_input(type2_InputId select, unsigned int diID)
// {
//     char temp[25];
//     std::string pkt;

//     if(select == type2_InputId::PRESSURE_SENSOR){
//         pkt = FEEDWATER_PRESSURE_SENSOR_ID;
//     }

//     std::sprintf(temp, "%02x>", diID);
//     for(int i=0;i<strlen(temp);i++){
//         temp[i] = toupper(temp[i]);
//     }
//     pkt += temp;

//     io_device_ << pkt.c_str();
// }

// void CSDIO::set_type2_timings(type2_timing select, unsigned int value)
// {
//     char temp[25];
//     std::string pkt;

//     if(select == type2_timing::RINSING_VALVE_ON_TIME){
//         pkt = RINSING_VALVE_ON_TIME_ID;
//     }else if(select == type2_timing::DIVERSION_VALVE_ON_TIME){
//         pkt = DIVERSION_VALVE_ON_TIME_ID;
//     }else if(select == type2_timing::DIVERSION_VALVE_OFF_TIME){
//         pkt = DIVERSION_VALVE_OFF_TIME_ID;
//     }else if(select == type2_timing::PRESSURE_BUILD_TIME){
//         pkt = PRESSURE_BUILD_TIME_ID;
//     }

//     std::sprintf(temp, "%05x>", value);
//     for(int i=0;i<strlen(temp);i++){
//         temp[i] = toupper(temp[i]);
//     }
//     pkt += temp;

//     io_device_ << pkt.c_str();
// }

void CSDIO::set_type1_system_function(type1_function fnc, control mode)
{
    if(fnc == type1_function::SYSTEM){
        if(mode == control::CONTROL_ON){
            io_device_ << ENABLE_T1_PRODUCTION;
        }else{
            io_device_ << DISABLE_T1_PRODUCTION;
        }
    }else if(fnc == type1_function::RECURSION){
        if(mode == control::CONTROL_ON){
            io_device_ << ENABLE_T1_RECURSION;
        }else{
            io_device_ << DISABLE_T1_RECURSION;
        }
    }else if(fnc == type1_function::TOC){
        if(mode == control::CONTROL_ON){
            io_device_ << ENABLE_T1_TOC;
        }else{
            io_device_ << DISABLE_T1_TOC;
        }
    }
}

void CSDIO::set_dispenceMode(control mode)
{
    if(mode == control::CONTROL_ON){
        io_device_ << START_DISPENCING;
    }else{
        io_device_ << DISPENCING_STANDBY;
    }
}

void CSDIO::set_type1_output(type1_OutId select, unsigned int doID)
{
    char temp[25];
    std::string pkt;

    if(select == type1_OutId::TANK_PRESSURE_PUMP){
        pkt = TANK_PUMP_ID;
    }else if(select == type1_OutId::FEEDWATER_VALVE){
        pkt = T1_FEEDWATER_VALVE_ID;
    }else if(select == type1_OutId::ULTRA_PURE_PUMP){
        pkt = ULTRA_PURE_PUMP_ID;
    }else if(select == type1_OutId::UV_LIGHT){
        pkt = UV_LIGHT_ID;
    }else if(select == type1_OutId::RINSING_VALVE){
        pkt = T1_RINSING_VALVE_ID;
    }else if(select == type1_OutId::PRODUCT_VALVE){
        pkt = PRODUCT_VALVE_ID;
    }

    std::sprintf(temp, "%02x>", doID);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();
}

void CSDIO::set_type1_timings(type1_timing select, unsigned int value)
{
    char temp[25];
    std::string pkt;

    if(select == type1_timing::DISPENCING_COUNT){
        pkt = DIPECING_COUNT_ID;
    }else if(select == type1_timing::RECURSION_RUN_TIME){
        pkt = RECURSION_RUN_TIME_ID;
    } else if(select == type1_timing::RECURSION_PAUSE_TIME){
        pkt = RECURSION_PAUSE_TIME_ID;
    } else if(select == type1_timing::T1_RINSING_VALVE_ON_TIME){
        pkt = T1_RINSING_TIME_ID;
    }

    std::sprintf(temp, "%05x>", value);
    for(int i=0;i<strlen(temp);i++){
        temp[i] = toupper(temp[i]);
    }
    pkt += temp;

    io_device_ << pkt.c_str();
}

void CSDIO::reset_alarm(std::string alarm)
{
    io_device_ << alarm.c_str();
}

void CSDIO::on_com_read(std::string packet)
{
    if(packet == CONFIG_REQUEST){ // the card was reset and has lost its settings
        if(io_device_.is_idle()){load_io_settings();}
        return;
    }

    if(char(packet[1]) == '2'){
        if(char(packet[2]) =='{'){
            on_com_event(IOSysControl::IO_EVENT::TYPE2_STATE_STATUS, packet);
            // if (on_interrupt_event_handler_) {//notify interrupt
            // QApplication::postEvent(on_interrupt_event_handler_, new CMessageType2StateStatusInterrupt(packet));
            // }
        }
    }else if (char(packet[1]) == 'A'){
        if(char(packet[2]) =='L'){
            // notify leak alarm
            send_ack("XXX");
            on_com_event(IOSysControl::IO_EVENT::LEAK_ALARM, packet);
            // if (on_interrupt_event_handler_) {//notify interrupt
            // QApplication::postEvent(on_interrupt_event_handler_, new CMessageLeakAlarmInterrupt(packet));
            // }
        }
        if(char(packet[2]) =='U'){
            // notify uvfb alarm
            send_ack("XXX");
            on_com_event(IOSysControl::IO_EVENT::UV_FB_ALARM, packet);
            // if (on_interrupt_event_handler_) {//notify interrupt
            // QApplication::postEvent(on_interrupt_event_handler_, new CMessageuvfbAlarmInterrupt(packet));
            // }
        }
        if(char(packet[2]) =='P'){
            // notify pressure low alarm
            send_ack("XXX");
            on_com_event(IOSysControl::IO_EVENT::PRESSURE_LOW_ALARM, packet);
            // if (on_interrupt_event_handler_) {//notify interrupt
            // QApplication::postEvent(on_interrupt_event_handler_, new CMessagepressureLowAlarmInterrupt(packet));
            // }
        }
    }
    else if (char(packet[1]) == 'P'){
        if(char(packet[2]) =='R'){ //temperature and resistivity
            on_com_event(IOSysControl::IO_EVENT::TEMPERATURE_RESISTIVITY, packet);
            // if (on_interrupt_event_handler_) {//notify interrupt
            // QApplication::postEvent(on_interrupt_event_handler_, new CMessageTemperatureResistivityInterrupt(packet));
            // }
        }else if(char(packet[2]) =='L'){ // level
            on_com_event(IOSysControl::IO_EVENT::MEASURED_LEVEL, packet);
            // if (on_interrupt_event_handler_) {//notify interrupt
            // QApplication::postEvent(on_interrupt_event_handler_, new CMessageMeasuredLevelInterrupt(packet));
            // }
        }
    }
    else if (char(packet[1]) == 'V'){
        on_com_event(IOSysControl::IO_EVENT::EVENT_VERSION_INFO, packet);
        // if (on_interrupt_event_handler_) {//notify interrupt
        // QApplication::postEvent(on_interrupt_event_handler_, new CMessageVersionInfo(packet));
        // }
    }
}

void CSDIO::on_com_error(std::string error_string)
{
    state_=false;
    on_com_event(IOSysControl::IO_EVENT::EVENT_DISCONNECTED, error_string);
}

//void CSDIO::raise_exception(const char *message)
//{
//    if (mock_io_mode_) {
//        return;
//    }

//    if (!is_device_ready()) {
//        return;
//    }

//    state_ = false;

//    if (io_event_callback_.size() > 0) {
//        std::for_each(io_event_callback_.begin(), io_event_callback_.end(), [] (std::pair<std::string, IO_CONNECTION_EVENT_HANDLER> handler){
//            if (handler.second){
//                handler.second(CSDIO::DISCONNECTED);
//            }
//        });
//    }

//    throw std::runtime_error(message);
//}

void CSDIO::on_com_event(IOSysControl::IO_EVENT event, std::string eventInfo)
{
    if (io_event_callback_.size() > 0) {
        std::for_each(io_event_callback_.begin(), io_event_callback_.end(), [event, eventInfo] (std::pair<std::string, IOSysControl::IO_EVENT_HANDLER> handler){
            if (handler.second){
                handler.second(event, eventInfo);
            }
        });
    }
}

void CSDIO::configure_system_output()
{
    try{
        std::map<std::string,std::string> ioEnableMap;
        settingsAdapter::read_map(ioEnableMap, CFG_SYS_OUTPUT_EN_DIS);
        for(int i=0;i<MAX_DO;i++){
            if(ioEnableMap[std::to_string(i)] == "1"){
                CSDIO::instance_.enable_digital_output(i, control::CONTROL_ON);
            }else{
                CSDIO::instance_.enable_digital_output(i, control::CONTROL_OFF);
            }
        }
    }catch(...){}
}

void CSDIO::configure_system_variable_output()
{
    try{
        std::map<std::string,std::string> variableIOEnableMap;
        settingsAdapter::read_map(variableIOEnableMap, CFG_SYS_VARY_OUTPUT_EN_DIS);
        for(int i=0;i<MAX_AO;i++){
            if(variableIOEnableMap[std::to_string(i)] == "1"){
                CSDIO::instance_.enable_variable_output(i, control::CONTROL_ON);
            }else{
                CSDIO::instance_.enable_variable_output(i, control::CONTROL_OFF);
            }
        }
    }catch(...){}
}

void CSDIO::set_all_output_lo()
{
    for(int i=0;i<MAX_DO;i++){
        CSDIO::instance_.set_digital_output(i, control::CONTROL_OFF);
    }

}

void CSDIO::test_output_hi()
{
    //valve 1
    // CSDIO::instance_.enable_digital_output(0, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(0, control::CONTROL_ON);
    //valve 2
    // CSDIO::instance_.enable_digital_output(1, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(1, control::CONTROL_ON);
    //valve 3
    // CSDIO::instance_.enable_digital_output(2, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(2, control::CONTROL_ON);
    // //valve 4
    // CSDIO::instance_.enable_digital_output(3, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(3, control::CONTROL_ON);
    // //valve 5
    // CSDIO::instance_.enable_digital_output(4, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(4, control::CONTROL_ON);
    // //valve 6
    // CSDIO::instance_.enable_digital_output(5, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(5, control::CONTROL_ON);
    // //relay 1
    // CSDIO::instance_.enable_digital_output(6, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(6, control::CONTROL_ON);
    // //relay 2
    // CSDIO::instance_.enable_digital_output(7, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(7, control::CONTROL_ON);
    // //relay 3
    //CSDIO::instance_.enable_digital_output(8, control::CONTROL_ON);
    //CSDIO::instance_.set_digital_output(8, control::CONTROL_ON);
    // //relay 4
    // CSDIO::instance_.enable_digital_output(9, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(9, control::CONTROL_ON);
    // //relay 5
    // CSDIO::instance_.enable_digital_output(10, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(10, control::CONTROL_ON);
    //uv a
    // CSDIO::instance_.enable_digital_output(11, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(11, control::CONTROL_ON);
    // //uv b
    // CSDIO::instance_.enable_digital_output(12, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(12, control::CONTROL_ON);
    // //uv c
    // CSDIO::instance_.enable_digital_output(13, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(13, control::CONTROL_ON);
    // //uv d
    // CSDIO::instance_.enable_digital_output(14, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(14, control::CONTROL_ON);
    // relay 6
    // CSDIO::instance_.enable_digital_output(15, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(15, control::CONTROL_ON);
    // UV 2
    // CSDIO::instance_.enable_digital_output(16, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(16, control::CONTROL_ON);
    // UV 3
    // CSDIO::instance_.enable_digital_output(17, control::CONTROL_ON);
    // CSDIO::instance_.set_digital_output(17, control::CONTROL_ON);
}

void CSDIO::configure_cell_constant()
{
    try {
        std::map<std::string,std::string> cellConstantMap;
        settingsAdapter::read_map(cellConstantMap, CFG_SYS_CELL_CONSTANT);

        for(int i=0;i<MAX_CELL;i++){
            calibrate_cell_constant(i, std::stof(cellConstantMap[std::to_string(i)])*10000);
        }

    }catch(...){}


}

void CSDIO::configure_flowmeter_pulses()
{
    try {
        { // underflow pulses
            std::map<std::string,std::string> underFlowpulseMap;
            settingsAdapter::read_map(underFlowpulseMap, CFG_SYS_UNDERFLOW_PULSE_MAP);

            for(int i=0;i<MAX_FLOW;i++){
                calibrate_underflow_pulses(i, std::stoi(underFlowpulseMap[std::to_string(i)]));
            }
        }

        {// overflow pulses
            std::map<std::string,std::string> overFlowpulseMap;
            settingsAdapter::read_map(overFlowpulseMap, CFG_SYS_OVERFLOW_PULSE_MAP);

            for(int i=0;i<MAX_FLOW;i++){
                calibrate_overflow_pulses(i, std::stoi(overFlowpulseMap[std::to_string(i)]));
            }
        }

    }catch(...){}
}

// void CSDIO::set_on_interrupt_handler(void *handler)
// {
//     on_interrupt_event_handler_ = (QObject *)handler;
// }

void CSDIO::send_ack(std::string data)
{
    try{
        std::string pkt;
        pkt = ACK;
        pkt += data;
        pkt += "#";
        io_device_ << pkt.c_str();
    } catch (const std::exception&) {/*NOP*/}
}
