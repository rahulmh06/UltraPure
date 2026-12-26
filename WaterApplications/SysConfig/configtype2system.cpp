#include "configtype2system.h"
#include "ui_configtype2system.h"

#include "../include/settingsadapter.h"
#include "../include/t2_config.h"
#include "../include/configuration.h"

configtype2system::configtype2system(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::configtype2system)
{
    ui->setupUi(this);
    init_ui();
}

void configtype2system::init_ui()
{
    ui->comboBox_feedwaterpressuresensorid_2->clear();

    {
        QStringList inIDs;
        inIDs.append("SENSOR 1");
        inIDs.append("SENSOR 2");
        inIDs.append("SENSOR 3");
        inIDs.append("SENSOR 4");
        inIDs.append("SENSOR 5");
        inIDs.append("Select...");

        ui->comboBox_feedwaterpressuresensorid_2->addItems(inIDs);
        ui->comboBox_feedwaterpressuresensorid_2->setCurrentText("Select...");
    }

    {
        QStringList flowmeterIDs;
        flowmeterIDs.append("FLOW Meter 1");
        flowmeterIDs.append("FLOW Meter 2");
        flowmeterIDs.append("Select...");
        ui->comboBox_flowmeter->addItems(flowmeterIDs);
        ui->comboBox_flowmeter->setCurrentText("Select...");
    }


    {
        QStringList pressureIDs;
        pressureIDs.append("Pressue Sensor");
        pressureIDs.append("Select...");
        ui->comboBox_pressuresensor->addItems(pressureIDs);
        ui->comboBox_pressuresensor->setCurrentText("Select...");
    }

    load_type_2_system();
    load_type_2_timings();
    load_type_2_input();
    load_type_2_flowmeter();
    load_flowMeterPulses();
    load_type_2_pressureSensor();
}

configtype2system::~configtype2system()
{
    delete ui;
}

//---------------------------------------------

void configtype2system::load_type_2_system()
{
    try{
        bool val;
        settingsAdapter::read_bool(val, CFG_T2_ENABLE_SYSTEM);
        ui->checkBox_type2_system_control_2->setChecked(val);
    }catch(...){}
}

void configtype2system::save_type_2_system()
{
    settingsAdapter::write_bool(ui->checkBox_type2_system_control_2->isChecked(), CFG_T2_ENABLE_SYSTEM);
}

void configtype2system::on_pushButton_set_t2_system_2_clicked()
{
    save_type_2_system();
}
//------------------------------------
void configtype2system::load_type_2_timings()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_T2_RINSING_VALVE_ON_TIME);
        ui->spinBox_rinsingOnTime_2->setValue(val);
        settingsAdapter::read_uint(val, CFG_T2_DIVERSION_VALVE_ON_TIME);
        ui->spinBox_diversionOnTime_2->setValue(val);
        settingsAdapter::read_uint(val, CFG_T2_DIVERSION_VALVE_OFF_TIME);
        ui->spinBox_DiversionOffTime_2->setValue(val);
        settingsAdapter::read_uint(val, CFG_T2_PRESSURE_BUILD_TIME);
        ui->spinBox_pressureBulidTime_2->setValue(val);
    }catch(std::exception&){}

    try{
        settingsAdapter::read_uint(val, CFG_T2_RECIRCULATION_ON_TIME);
        ui->spinBox_recerculationOnTime->setValue(val);
        settingsAdapter::read_uint(val, CFG_T2_RECIRCULATION_OFF_TIME);
        ui->spinBox_recerculationOffTime->setValue(val);
    }catch(std::exception&){}
}

void configtype2system::save_type_2_timings()
{
    settingsAdapter::write_uint(ui->spinBox_rinsingOnTime_2->value(), CFG_T2_RINSING_VALVE_ON_TIME);
    settingsAdapter::write_uint(ui->spinBox_diversionOnTime_2->value(), CFG_T2_DIVERSION_VALVE_ON_TIME);
    settingsAdapter::write_uint(ui->spinBox_DiversionOffTime_2->value(), CFG_T2_DIVERSION_VALVE_OFF_TIME);
    settingsAdapter::write_uint(ui->spinBox_pressureBulidTime_2->value(), CFG_T2_PRESSURE_BUILD_TIME);
    settingsAdapter::write_uint(ui->spinBox_recerculationOnTime->value(), CFG_T2_RECIRCULATION_ON_TIME);
    settingsAdapter::write_uint(ui->spinBox_recerculationOffTime->value(), CFG_T2_RECIRCULATION_OFF_TIME);
}
//------------------------------------

void configtype2system::load_type_2_flowmeter()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_T2_ENABLE_FLOWMETER);
        ui->comboBox_flowmeter->setCurrentIndex(val);
    }catch(std::exception&){}
}
void configtype2system::save_type_2_flowmeter()
{
    settingsAdapter::write_uint(ui->comboBox_flowmeter->currentIndex(), CFG_T2_ENABLE_FLOWMETER);
}
//------------------------------------

void configtype2system::load_flowMeterPulses()
{
    try {
        {
            std::map<std::string,std::string> underFlowpulseMap;
            settingsAdapter::read_map(underFlowpulseMap, CFG_SYS_UNDERFLOW_PULSE_MAP);

            ui->spinBox_underFlowPulses->setValue(std::stoi(underFlowpulseMap[std::to_string(ui->comboBox_flowmeter->currentIndex())]));
        }
        {
            std::map<std::string,std::string> overFlowpulseMap;
            settingsAdapter::read_map(overFlowpulseMap, CFG_SYS_OVERFLOW_PULSE_MAP);
            ui->spinBox_overFlowPulses->setValue(std::stoi(overFlowpulseMap[std::to_string(ui->comboBox_flowmeter->currentIndex())]));
        }
    }catch(...){}
}

void configtype2system::save_flowMeterPulses()
{
    {
        std::map<std::string,std::string> underFlowpulseMap;
        for(int i=0;i<MAX_FLOW;i++){
            underFlowpulseMap[std::to_string(i)] ="0";
        }
        underFlowpulseMap[std::to_string(ui->comboBox_flowmeter->currentIndex())] = std::to_string(ui->spinBox_underFlowPulses->value());

        settingsAdapter::write_map(underFlowpulseMap, CFG_SYS_UNDERFLOW_PULSE_MAP);
    }
    {
        std::map<std::string,std::string> overFlowpulseMap;
        for(int i=0;i<MAX_FLOW;i++){
            overFlowpulseMap[std::to_string(i)] ="0";
        }
        overFlowpulseMap[std::to_string(ui->comboBox_flowmeter->currentIndex())] = std::to_string(ui->spinBox_overFlowPulses->value());
        settingsAdapter::write_map(overFlowpulseMap, CFG_SYS_OVERFLOW_PULSE_MAP);
    }
}

//------------------------------------
void configtype2system::save_type_2_input()
{
    int val = ui->comboBox_feedwaterpressuresensorid_2->currentIndex();

    settingsAdapter::write_uint(val, CFG_T2_IN_FEEDWATER_PRESSURE_SW);
}

void configtype2system::load_type_2_input()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val,  CFG_T2_IN_FEEDWATER_PRESSURE_SW);
        if(val < MAX_DI){
            ui->comboBox_feedwaterpressuresensorid_2->setCurrentIndex(val);
        }else{
            ui->comboBox_feedwaterpressuresensorid_2->setCurrentIndex(MAX_DI);
        }

    }catch(std::exception&){ /*no configuration available*/}

}
//--------------------------------------------
void configtype2system::load_type_2_pressureSensor()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_T2_ENABLE_PRESSURE_SENSOR);
        ui->comboBox_pressuresensor->setCurrentIndex(val);

        settingsAdapter::read_uint(val, CFG_T2_PRESSURE_MIN);
        ui->spinBox_minPressure->setValue(val);
        settingsAdapter::read_uint(val, CFG_T2_PRESSURE_MAX);
        ui->spinBox_maxPressure->setValue(val);
        settingsAdapter::read_uint(val, CFG_T2_PRESSURE_SAFE_SYSTEM_OFF);
        ui->spinBox_safeSystemOffPressure->setValue(val);
    }catch(std::exception&){}
}

void configtype2system::save_type_2_pressureSensor()
{
    settingsAdapter::write_uint(ui->comboBox_pressuresensor->currentIndex(), CFG_T2_ENABLE_PRESSURE_SENSOR);
    settingsAdapter::write_uint(ui->spinBox_minPressure->value(), CFG_T2_PRESSURE_MIN);
    settingsAdapter::write_uint(ui->spinBox_maxPressure->value(), CFG_T2_PRESSURE_MAX);
    settingsAdapter::write_uint(ui->spinBox_safeSystemOffPressure->value(), CFG_T2_PRESSURE_SAFE_SYSTEM_OFF);
}
//--------------------------------------------
void configtype2system::on_pushButton_initializetype2syatem_2_clicked()
{
    save_type_2_input();
    save_type_2_timings();
    save_type_2_flowmeter();
    save_flowMeterPulses();
    save_type_2_pressureSensor();
}

void configtype2system::on_pushButtonclose_clicked()
{
    close();
}

