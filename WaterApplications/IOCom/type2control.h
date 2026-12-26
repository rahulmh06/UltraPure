#ifndef TYPE2CONTROL_H
#define TYPE2CONTROL_H

#include <string>
// #include "sdio/sdio.h"
#include "sdio/commands.h"

class type2control
{
public:
    type2control();
    void load_type_2_config();
    void set_productionMode(control mode); // start-stop
    void set_temperature_comp(std::string stat);
    void enable_recirculation(std::string stat);

private:
    void set_type2_system();  // disable-enable
    // void set_recirculation(); // disable-enable
    void load_output_settings();
    void set_type2_output(type2_OutId select, unsigned int doID); // valve-relay id set.
    void set_type2_variable_output(type2_VariableOutId select, unsigned int doID, unsigned int value); // variable id + percent value set.
    void load_input_settings();
    void set_type2_input(type2_InputId select, unsigned int diID); // pressure sensor
    void load_timing();
    void set_type2_timings(type2_timing select, unsigned int value); // function timing

    void load_conductivity_settings();

private:
    std::string temp_comp_;
    std::string recirculation_; // as last set by the operator
    bool sys_t2_enable_=false;
    // bool sys_recirculation_enable_=false;
};

#endif // TYPE2CONTROL_H
