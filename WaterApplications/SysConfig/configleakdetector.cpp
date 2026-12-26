#include "configleakdetector.h"
#include "ui_configleakdetector.h"

#include "../include/settingsadapter.h"
#include "../include/configuration.h"

configleakdetector::configleakdetector(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::configleakdetector)
{
    ui->setupUi(this);
    load_leak_detector();
}

configleakdetector::~configleakdetector()
{
    delete ui;
}

void configleakdetector::load_leak_detector()
{
    try{
        bool val;
        settingsAdapter::read_bool(val, CFG_SYS_LEAKDETECTOR_1);
        ui->checkBox_enable_leak1->setChecked(val);
        settingsAdapter::read_bool(val, CFG_SYS_LEAKDETECTOR_2);
        ui->checkBox_enable_leak2->setChecked(val);
    }catch(...){}
}

void configleakdetector::save_leak_detector()
{
    settingsAdapter::write_bool(ui->checkBox_enable_leak1->isChecked(), CFG_SYS_LEAKDETECTOR_1);
    settingsAdapter::write_bool(ui->checkBox_enable_leak2->isChecked(), CFG_SYS_LEAKDETECTOR_2);
}

// void configleakdetector::enable_leak_detector()
// {
    // if(ui->checkBox_enable_leak1->isChecked()){
    //     IOCom::enable_leak_detector(1);
    // }

    // if(ui->checkBox_enable_leak2->isChecked()){
    //     IOCom::enable_leak_detector(2);
    // }
// }

void configleakdetector::on_pushButtonclose_clicked()
{
    close();
}

void configleakdetector::on_pushButton_enableLeak_clicked()
{
    save_leak_detector();
    // enable_leak_detector();
}

