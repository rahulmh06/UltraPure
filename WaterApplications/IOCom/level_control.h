#ifndef LEVEL_CONTROL_H
#define LEVEL_CONTROL_H

#include"sdio/commands.h"
#include <string>

class level_control
{
public:
    level_control();
    void load_level_config();
    void calibrate_level(std::string calLvl, unsigned int val);

private:
    void enable_level_measurement(unsigned int id, control value);

    void load_level_calibration();
    void load_level_setpoints();

    void calibrate_level_full(unsigned int val);
    void calibrate_level_empty(unsigned int val);

    void calibrate_level_min(unsigned int val);
    void calibrate_level_max(unsigned int val);
    void calibrate_level_start(unsigned int val);
    void calibrate_level_liters(unsigned int val);
    private:
    bool level_eneable_=false;
};

#endif // LEVEL_CONTROL_H
