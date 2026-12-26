#ifndef CIO_H
#define CIO_H

#include "cserialio.h"
#include "../include/SDIO/iosyscontrol.h"

#include "leakdetector.h"
#include "level_control.h"
#include "type2control.h"
#include "type1control.h"
#include "sysinfo.h"

#define NONCOPYABLE(Type) Type(const Type&)=delete; Type& operator=(const Type&)=delete

class QObject;


class CSDIO
{
    NONCOPYABLE(CSDIO);
private:
    CSDIO();
    ~CSDIO();

public:

    void register_event_handler(const std::string& uid, IOSysControl::IO_EVENT_HANDLER handler){
        io_event_callback_[uid] = handler;
    }

    void clear_event_handler(const std::string& uid){
        if(!io_event_callback_.empty() && io_event_callback_.find(uid) != io_event_callback_.end())
            io_event_callback_.erase(uid);
    }

    enum class type1_OutId{
        TANK_PRESSURE_PUMP,
        FEEDWATER_VALVE,
        ULTRA_PURE_PUMP,
        UV_LIGHT,
        RINSING_VALVE,
        PRODUCT_VALVE
    };


    enum class type1_timing{
        DISPENCING_COUNT,
        RECURSION_RUN_TIME,
        RECURSION_PAUSE_TIME,
        T1_RINSING_VALVE_ON_TIME
    };

    enum class type1_function{
        CONTROL_UNDEFINED,
        SYSTEM,
        RECURSION,
        TOC
    };

    void enable_leak_detection(LEAKDETECTOR_Id id, control value);
    void ack_leak_alarm(unsigned int id);

    void set_digital_output(unsigned int id, control value);

    void ack_uvfb_alarm(unsigned int id);

    void enable_pressure_sensor(unsigned int id, control value);

    void enable_flow_measurement(unsigned int id, control value);

    void enable_cell_measurement(unsigned int id, control value);
    void enable_cell_temperature_comp(unsigned int id, control value);
    void enable_dispaly_cell_data(unsigned int id, control value);

    void calibrate_underflow_pulses(unsigned int id, unsigned int val);
    void calibrate_overflow_pulses(unsigned int id, unsigned int val);

    void calibrate_cell_constant(unsigned int id, unsigned int val);

    void set_cell_referance_resistor(unsigned int id, unsigned int val);
    void set_temperature_referance_resistor(unsigned int id, unsigned int val);

    //----type 1 production control
    void set_type1_system_function(type1_function fnc, control mode);
    void set_dispenceMode(control mode);
    void set_type1_output(type1_OutId select, unsigned int doID);
    void set_type1_timings(type1_timing select, unsigned int value);

    void reset_alarm(std::string alarm);

    //==========================
public:
    void ini();
    void fini();

    void get_sys_info(std::string query);
    void set_sys_info(std::string infoType, std::string info);
    void get_port_list(std::string &portList);

    void enable_digital_output(unsigned int id, control value);
    void enable_variable_output(unsigned int id, control value);
    void enable_uvfb_detection(unsigned int id, control value);

    void enable_temp_comp(std::string stat);

    unsigned int get_system_configuration(){return system_config_;}

private:
    void load_io_settings();
    void load_system_configuration();

    void send_ack(std::string data);
    void on_com_read(std::string packet);
    void on_com_error(std::string error_string);
    void on_com_event(IOSysControl::IO_EVENT event, std::string eventInfo);

public:
    static                              CSDIO instance_;
    CSerialInterface                    io_device_;
    type2control                        tp2_;
    level_control                       level_;

private:
    std::map<std::string, IOSysControl::IO_EVENT_HANDLER> io_event_callback_;

    std::string                       com_port_;
    unsigned int                    baud_rate_;
    bool                            state_=false;

private:
    leakdetector    lkdtr_;
    type1control    tp1_;
    sysinfo         sysinfo_;
    unsigned int    system_config_;

    void configure_system_output();
    void configure_system_variable_output();
    void set_all_output_lo();
    void test_output_hi();
    void configure_cell_constant();
    void configure_flowmeter_pulses();
};


#endif // CIO_H
