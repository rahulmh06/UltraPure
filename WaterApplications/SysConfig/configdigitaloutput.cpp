#include "configdigitaloutput.h"
#include "ui_configdigitaloutput.h"

#include "../include/settingsadapter.h"
#include "../include/t1_config.h"
#include "../include/t2_config.h"
#include "../include/configuration.h"

configDigitalOutput::configDigitalOutput(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::configDigitalOutput)
{
    ui->setupUi(this);
    init_ui();
}

configDigitalOutput::~configDigitalOutput()
{
    delete ui;
}

void configDigitalOutput::init_ui()
{
    QStringList outIDs;
    outIDs.append("Valve 1");
    outIDs.append("Valve 2");
    outIDs.append("Valve 3");
    outIDs.append("Valve 4");
    outIDs.append("Valve 5");
    outIDs.append("Valve 6");
    outIDs.append("Relay 1");
    outIDs.append("Relay 2");
    outIDs.append("Relay 3");
    outIDs.append("Relay 4");
    outIDs.append("Relay 5");
    outIDs.append("UV 1_a");
    outIDs.append("UV 1_b");
    outIDs.append("UV 1_c");
    outIDs.append("UV 1_d");
    outIDs.append("Relay 6");
    outIDs.append("UV 2");
    outIDs.append("UV 3");
    outIDs.append("Select...");

    QStringList outVaryIDs;
    outVaryIDs.append("Variable 1");
    outVaryIDs.append("Variable 2");
    outVaryIDs.append("Variable 3");
    outVaryIDs.append("Variable 4");
    outVaryIDs.append("Select...");

    QStringList uvFbIDs;
    uvFbIDs.append("UV feedback 1");
    uvFbIDs.append("UV feedback 2");
    uvFbIDs.append("UV feedback 3");
    uvFbIDs.append("Select...");

    // type 2-------------------------------------------------------------
    {
        ui->comboBox_feedwaterpumpId->clear();
        ui->comboBox_feedwaterpumpId->addItems(outIDs);
        ui->comboBox_feedwaterpumpId->setCurrentText("Select...");

        ui->comboBox_feedwatervalveid->clear();
        ui->comboBox_feedwatervalveid->addItems(outIDs);
        ui->comboBox_feedwatervalveid->setCurrentText("Select...");

        ui->comboBox_rinsingvalveid->clear();
        ui->comboBox_rinsingvalveid->addItems(outIDs);
        ui->comboBox_rinsingvalveid->setCurrentText("Select...");

        ui->comboBox_diversionvalveid->clear();
        ui->comboBox_diversionvalveid->addItems(outIDs);
        ui->comboBox_diversionvalveid->setCurrentText("Select...");

        ui->comboBox_permiatevalveid->clear();
        ui->comboBox_permiatevalveid->addItems(outIDs);
        ui->comboBox_permiatevalveid->setCurrentText("Select...");

        ui->comboBox_edioutid->clear();
        ui->comboBox_edioutid->addItems(outIDs);
        ui->comboBox_edioutid->setCurrentText("Select...");

        ui->comboBox_recirculationPump->clear();
        ui->comboBox_recirculationPump->addItems(outIDs);
        ui->comboBox_recirculationPump->setCurrentText("Select...");

        ui->comboBox_recirculationValve->clear();
        ui->comboBox_recirculationValve->addItems(outIDs);
        ui->comboBox_recirculationValve->setCurrentText("Select...");

        load_type_2_output();
    }

    // type 2 variable-------------------------------------------------------------
    {
        ui->comboBox_ropumpid->clear();
        ui->comboBox_ropumpid->addItems(outVaryIDs);
        ui->comboBox_ropumpid->setCurrentText("Select...");

        ui->comboBox_ediCurrent->clear();
        ui->comboBox_ediCurrent->addItems(outVaryIDs);
        ui->comboBox_ediCurrent->setCurrentText("Select...");

        load_type_2_variable_output();
    }

    // type 1-------------------------------------------------------------
    {
        ui->comboBox_t1_tankPump_id->clear();
        ui->comboBox_t1_tankPump_id->addItems(outIDs);
        ui->comboBox_t1_tankPump_id->setCurrentText("Select...");

        ui->comboBox_t1_feedwaterValve_id->clear();
        ui->comboBox_t1_feedwaterValve_id->addItems(outIDs);
        ui->comboBox_t1_feedwaterValve_id->setCurrentText("Select...");

        ui->comboBox_t1_ultrapurePump_id->clear();
        ui->comboBox_t1_ultrapurePump_id->addItems(outIDs);
        ui->comboBox_t1_ultrapurePump_id->setCurrentText("Select...");

        ui->comboBox_t1_uvLight_id->clear();
        ui->comboBox_t1_uvLight_id->addItems(outIDs);
        ui->comboBox_t1_uvLight_id->setCurrentText("Select...");

        ui->comboBox_t1_rinsingvalve_id->clear();
        ui->comboBox_t1_rinsingvalve_id->addItems(outIDs);
        ui->comboBox_t1_rinsingvalve_id->setCurrentText("Select...");

        ui->comboBox_productionValve_id->clear();
        ui->comboBox_productionValve_id->setCurrentText("Select...");
        ui->comboBox_productionValve_id->addItems(outIDs);

        load_type_1_output();

        ui->comboBox_t1_uvfeedbackid->addItems(uvFbIDs);
        ui->comboBox_t1_uvfeedbackid->setCurrentText("Select...");
        load_type_1_UV_feedback();
    }
}

void configDigitalOutput::load_type_1_UV_feedback()
{
    try{
        unsigned int val;
        settingsAdapter::read_uint(val, CFG_T1_OUT_UV_LIGHT_FEEDBACK);
        if(val<MAX_UVFB){
            ui->comboBox_t1_uvfeedbackid->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_uvfeedbackid->setCurrentIndex(MAX_UVFB);
        }
    }catch(...){}
}

void configDigitalOutput::save_type_1_UV_feedback()
{
    settingsAdapter::write_uint(ui->comboBox_t1_uvfeedbackid->currentIndex(), CFG_T1_OUT_UV_LIGHT_FEEDBACK);
}

void configDigitalOutput::load_type_1_output()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_T1_OUT_FEEDWATER_PUMP);
        if(val<MAX_DO){
            ui->comboBox_t1_tankPump_id->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_tankPump_id->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T1_OUT_FEEDWATER_VALVE);
        if(val<MAX_DO){
            ui->comboBox_t1_feedwaterValve_id->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_feedwaterValve_id->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T1_OUT_ULTRA_PURE_PUMP);
        if(val<MAX_DO){
            ui->comboBox_t1_ultrapurePump_id->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_ultrapurePump_id->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T1_OUT_UV_LIGHT_VALVE);
        if(val<MAX_DO){
            ui->comboBox_t1_uvLight_id->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_uvLight_id->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T1_OUT_RINSING_VALVE);
        if(val<MAX_DO){
            ui->comboBox_t1_rinsingvalve_id->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_rinsingvalve_id->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T1_OUT_PERMIATE_VALVE);
        if(val<MAX_DO){
            ui->comboBox_productionValve_id->setCurrentIndex(val);
        }else{
            ui->comboBox_productionValve_id->setCurrentIndex(MAX_DO);
        }
    }catch(std::exception&){ /*no configuration available*/}
}

void configDigitalOutput::save_type_1_output()
{
    settingsAdapter::write_uint(ui->comboBox_t1_tankPump_id->currentIndex(), CFG_T1_OUT_FEEDWATER_PUMP);
    settingsAdapter::write_uint(ui->comboBox_t1_feedwaterValve_id->currentIndex(), CFG_T1_OUT_FEEDWATER_VALVE);
    settingsAdapter::write_uint(ui->comboBox_t1_ultrapurePump_id->currentIndex(), CFG_T1_OUT_ULTRA_PURE_PUMP);
    settingsAdapter::write_uint(ui->comboBox_t1_uvLight_id->currentIndex(), CFG_T1_OUT_UV_LIGHT_VALVE);
    settingsAdapter::write_uint(ui->comboBox_t1_rinsingvalve_id->currentIndex(), CFG_T1_OUT_RINSING_VALVE);
    settingsAdapter::write_uint(ui->comboBox_productionValve_id->currentIndex(), CFG_T1_OUT_PERMIATE_VALVE);
}

void configDigitalOutput::load_type_2_output()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_T2_OUT_FEEDWATER_PUMP);
        if(val<MAX_DO){
            ui->comboBox_feedwaterpumpId->setCurrentIndex(val);
        }else{
            ui->comboBox_feedwaterpumpId->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T2_OUT_FEEDWATER_VALVE);
        if(val<MAX_DO){
            ui->comboBox_feedwatervalveid->setCurrentIndex(val);
        }else{
            ui->comboBox_feedwatervalveid->setCurrentIndex(MAX_DO);
        }

        settingsAdapter::read_uint(val, CFG_T2_OUT_RINSING_VALVE);
        if(val<MAX_DO){
            ui->comboBox_rinsingvalveid->setCurrentIndex(val);
        }else{
            ui->comboBox_rinsingvalveid->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T2_OUT_DIVERSION_VALVE);
        if(val<MAX_DO){
            ui->comboBox_diversionvalveid->setCurrentIndex(val);
        }else{
            ui->comboBox_diversionvalveid->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T2_OUT_PERMIATE_VALVE);
        if(val<MAX_DO){
            ui->comboBox_permiatevalveid->setCurrentIndex(val);
        }else{
            ui->comboBox_permiatevalveid->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T2_OUT_EDI_VALVE);
        if(val<MAX_DO){
            ui->comboBox_edioutid->setCurrentIndex(val);
        }else{
            ui->comboBox_edioutid->setCurrentIndex(MAX_DO);
        }
    }catch(std::exception&){ /*no configuration available*/}

    try{
        settingsAdapter::read_uint(val, CFG_T2_RECIRCULATION_PUMP);
        if(val<MAX_DO){
            ui->comboBox_recirculationPump->setCurrentIndex(val);
        }else{
            ui->comboBox_recirculationPump->setCurrentIndex(MAX_DO);
        }
        settingsAdapter::read_uint(val, CFG_T2_RECIRCULATION_VALVE);
        if(val<MAX_DO){
            ui->comboBox_recirculationValve->setCurrentIndex(val);
        }else{
            ui->comboBox_recirculationValve->setCurrentIndex(MAX_DO);
        }
    }catch(std::exception&){ /*no configuration available*/}
}

void configDigitalOutput::load_type_2_variable_output()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_T2_OUT_RO_PUMP_VARY);
        if(val<MAX_AO){
            ui->comboBox_ropumpid->setCurrentIndex(val);
        }else{
            ui->comboBox_ropumpid->setCurrentIndex(MAX_DO);
        }

        settingsAdapter::read_uint(val, CFG_T2_OUT_RO_PUMP_PERCENT);
        if(val<=1000){
            ui->spinBox_roPercentOn->setValue(val);
        }else{
            ui->spinBox_roPercentOn->setValue(0);
        }

        settingsAdapter::read_uint(val, CFG_T2_OUT_EDI_CURRENT_VARY);
        if(val<MAX_AO){
            ui->comboBox_ediCurrent->setCurrentIndex(val);
        }else{
            ui->comboBox_ediCurrent->setCurrentIndex(MAX_DO);
        }

        settingsAdapter::read_uint(val, CFG_T2_OUT_EDI_CURRENT_PERCENT);
        if(val<=1000){
            ui->spinBox_EDIPercentCurrent->setValue(val);
        }else{
            ui->spinBox_EDIPercentCurrent->setValue(0);
        }

    }catch(...){}
}

void configDigitalOutput::save_type_2_output()
{
    settingsAdapter::write_uint(ui->comboBox_feedwaterpumpId->currentIndex(), CFG_T2_OUT_FEEDWATER_PUMP);
    settingsAdapter::write_uint(ui->comboBox_feedwatervalveid->currentIndex(), CFG_T2_OUT_FEEDWATER_VALVE);
    settingsAdapter::write_uint(ui->comboBox_rinsingvalveid->currentIndex(), CFG_T2_OUT_RINSING_VALVE);
    settingsAdapter::write_uint(ui->comboBox_diversionvalveid->currentIndex(), CFG_T2_OUT_DIVERSION_VALVE);
    settingsAdapter::write_uint(ui->comboBox_permiatevalveid->currentIndex(), CFG_T2_OUT_PERMIATE_VALVE);
    settingsAdapter::write_uint(ui->comboBox_edioutid->currentIndex(), CFG_T2_OUT_EDI_VALVE);
    settingsAdapter::write_uint(ui->comboBox_recirculationPump->currentIndex(), CFG_T2_RECIRCULATION_PUMP);
    settingsAdapter::write_uint(ui->comboBox_recirculationValve->currentIndex(), CFG_T2_RECIRCULATION_VALVE);
}

void configDigitalOutput::save_type_2_variable_output()
{
    settingsAdapter::write_uint(ui->comboBox_ropumpid->currentIndex(), CFG_T2_OUT_RO_PUMP_VARY);
    settingsAdapter::write_uint(ui->spinBox_roPercentOn->value(), CFG_T2_OUT_RO_PUMP_PERCENT);

    settingsAdapter::write_uint(ui->comboBox_ediCurrent->currentIndex(), CFG_T2_OUT_EDI_CURRENT_VARY);
    settingsAdapter::write_uint(ui->spinBox_EDIPercentCurrent->value(), CFG_T2_OUT_EDI_CURRENT_PERCENT);
}

void configDigitalOutput::on_pushButtonclose_clicked()
{
    close();
}

void configDigitalOutput::save_output_enable_disable_config()
{
    {
        std::map<std::string,std::string> ioEnableMap;
        for(int i=0;i<MAX_DO;i++){
            ioEnableMap[std::to_string(i)] ="0";
        }
        ioEnableMap[std::to_string(ui->comboBox_feedwaterpumpId->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_feedwatervalveid->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_ropumpid->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_rinsingvalveid->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_diversionvalveid->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_permiatevalveid->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_edioutid->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_t1_tankPump_id->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_t1_feedwaterValve_id->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_t1_ultrapurePump_id->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_t1_rinsingvalve_id->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_productionValve_id->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_t1_uvLight_id->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_recirculationPump->currentIndex())] ="1";
        ioEnableMap[std::to_string(ui->comboBox_recirculationValve->currentIndex())] ="1";
        settingsAdapter::write_map(ioEnableMap, CFG_SYS_OUTPUT_EN_DIS);
    }
    {
        std::map<std::string,std::string> variableIOEnableMap;
        for(int i=0;i<MAX_AO;i++){
            variableIOEnableMap[std::to_string(i)] ="0";
        }
        variableIOEnableMap[std::to_string(ui->comboBox_ropumpid->currentIndex())] ="1";
        variableIOEnableMap[std::to_string(ui->comboBox_ediCurrent->currentIndex())] ="1";
        settingsAdapter::write_map(variableIOEnableMap, CFG_SYS_VARY_OUTPUT_EN_DIS);
    }
}

void configDigitalOutput::on_pushButton_setOutput_clicked()
{
    save_type_1_output();

    save_type_2_output();

    save_type_2_variable_output();

    save_type_1_UV_feedback();

    save_output_enable_disable_config();

    close();
}

