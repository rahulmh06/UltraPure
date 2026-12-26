#include "configleveldetector.h"
#include "ui_configleveldetector.h"

#include "../include/level_config.h"
#include "../include/settingsadapter.h"
// #include "../include/SDIO/iocom.h"

configleveldetector::configleveldetector(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::configleveldetector)
{
    ui->setupUi(this);
    init_ui();
}

configleveldetector::~configleveldetector()
{
    delete ui;
}

void configleveldetector::init_ui()
{
    load_level_enable();
    load_level_setpoints();
    load_level_calibration();
}

//------------------------------
void configleveldetector::load_level_enable()
{
    try{
        bool val;
        settingsAdapter::read_bool(val, CFG_LEVEL_ENABLE);
        ui->checkBox_enable_levelmes->setChecked(val);
    }catch(...){}

}

void configleveldetector::save_level_enable()
{
    bool enLvl = ui->checkBox_enable_levelmes->isChecked();
    settingsAdapter::write_bool(enLvl, CFG_LEVEL_ENABLE);
}

void configleveldetector::on_pushButton_enablelevel_clicked()
{
    save_level_enable();
}

//-----------------------------------------------

void configleveldetector::load_level_calibration()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_EMPTY);
        ui->spinBox_empty->setValue(val);
        settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_FULL);
        ui->spinBox_full->setValue(val);
    }catch(std::exception&){}
}

void configleveldetector::save_level_calibration()
{
    settingsAdapter::write_uint(ui->spinBox_empty->value(), CFG_LEVEL_CALIBRATION_EMPTY);
    settingsAdapter::write_uint(ui->spinBox_full->value(), CFG_LEVEL_CALIBRATION_FULL);
}

void configleveldetector::on_pushButton_empty_clicked()
{
    save_level_calibration();
}

void configleveldetector::on_pushButton_full_clicked()
{
    save_level_calibration();
}
//-----------------------------------------------
void configleveldetector::load_level_setpoints()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MIN);
        ui->spinBox_min->setValue(val);
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_MAX);
        ui->spinBox_max->setValue(val);
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_START);
        ui->spinBox_start->setValue(val);
        settingsAdapter::read_uint(val, CFG_LEVEL_SETPOINT_LITERS);
        ui->spinBox_liters->setValue(val);
    }catch(std::exception&){}
}

void configleveldetector::save_level_setpoints()
{
    settingsAdapter::write_uint(ui->spinBox_min->value(), CFG_LEVEL_SETPOINT_MIN);
    settingsAdapter::write_uint(ui->spinBox_max->value(), CFG_LEVEL_SETPOINT_MAX);
    settingsAdapter::write_uint(ui->spinBox_start->value(), CFG_LEVEL_SETPOINT_START);
    settingsAdapter::write_uint(ui->spinBox_liters->value(), CFG_LEVEL_SETPOINT_LITERS);
}

void configleveldetector::on_pushButton_minmaxstart_clicked()
{
    save_level_setpoints();
}

//-----------------------------------------------
void configleveldetector::on_pushButtonclose_clicked()
{
    close();
}
//-----------------------------------------------

// void configleveldetector::load_level_device_settings()
// {
//     unsigned int val;
//     try{
//         settingsAdapter::read_uint(val, CFG_LEVEL_CALIBRATION_EMPTY);

//         if(val){
//             ui->checkBox_enable_levelmes->setChecked(true);
//         }else{
//             ui->checkBox_enable_levelmes->setChecked(false);
//         }
//     }catch(...){}
// }

// void configleveldetector::save_level_device_settings()
// {
//     unsigned int val = ui->checkBox_enable_levelmes->isChecked()? 1:0;
//     settingsAdapter::write_uint(val, CFG_LEVEL_CALIBRATION_EMPTY);
//     enable_level_device_settings();
// }

// void configleveldetector::enable_level_device_settings()
// {
//     // IOCom::enable_level_measurement(ui->checkBox_enable_levelmes->isChecked());
// }

// void configleveldetector::enable_level_calibration()
// {
//     IOCom::calibrate_level("empty", ui->spinBox_empty->value());
//     IOCom::calibrate_level("full", ui->spinBox_full->value());
// }


// void configleveldetector::enable_level_setpoints()
// {
//     IOCom::calibrate_level("min", ui->spinBox_min->value()*10);
//     IOCom::calibrate_level("max", ui->spinBox_max->value()*10);
//     IOCom::calibrate_level("start", ui->spinBox_start->value()*10);
//     IOCom::calibrate_level("liters", ui->spinBox_liters->value()*10);
// }
