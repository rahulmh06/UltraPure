#include "configconductivity.h"
#include "ui_configconductivity.h"
// #include "customEvents/custom_gui_events.h"
#include "../include/settingsadapter.h"
// #include "../include/SDIO/iocom.h"
#include "../include/t1_config.h"
#include "../include/t2_config.h"
#include "../include/configuration.h"

configConductivity::configConductivity(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::configConductivity)
{
    ui->setupUi(this);
    init_ui();
}

configConductivity::~configConductivity()
{
    delete ui;
}

void configConductivity::init_ui()
{
    QStringList cellIDs;
    cellIDs.append("NA 1");
    cellIDs.append("NA 2");
    cellIDs.append("NA 3");
    cellIDs.append("NA 4");
    cellIDs.append("NA 5");
    cellIDs.append("NA 6");
    cellIDs.append("Cell 1");
    cellIDs.append("Cell 2");
    cellIDs.append("Cell 3");
    cellIDs.append("Cell 4");
    cellIDs.append("Cell 5");
    cellIDs.append("Cell 6");
    cellIDs.append("Select...");

    // type 2-------------------------------------------------------------
    {
        ui->comboBox_feedwatecellId->clear();
        ui->comboBox_revOsmcellid->clear();
        ui->comboBox_type2cellid->clear();
        ui->comboBox_tankcellid->clear();
        ui->comboBox_feedwatecellId->addItems(cellIDs);
        ui->comboBox_feedwatecellId->setCurrentText("Select...");
        ui->comboBox_revOsmcellid->addItems(cellIDs);
        ui->comboBox_revOsmcellid->setCurrentText("Select...");
        ui->comboBox_type2cellid->addItems(cellIDs);
        ui->comboBox_type2cellid->setCurrentText("Select...");
        ui->comboBox_tankcellid->addItems(cellIDs);
        ui->comboBox_tankcellid->setCurrentText("Select...");
        load_type_2_cell();
    }
    // type 1-------------------------------------------------------------
    {
        ui->comboBox_t1_pointofusecellid->clear();
        ui->comboBox_t1_pointofusecellid->addItems(cellIDs);
        ui->comboBox_t1_pointofusecellid->setCurrentText("Select...");
        load_type_1_cell();
    }

    load_cell_constant_config();
}

void configConductivity::load_type_2_cell()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_FEED_WATER);
        if(val<MAX_CELL){
            ui->comboBox_feedwatecellId->setCurrentIndex(val);
        }else{
            ui->comboBox_feedwatecellId->setCurrentIndex(MAX_CELL);
        }
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_REV_OSM);
        if(val<MAX_CELL){
            ui->comboBox_revOsmcellid->setCurrentIndex(val);
        }else{
            ui->comboBox_revOsmcellid->setCurrentIndex(MAX_CELL);
        }
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_TYPE_2);
        if(val<MAX_CELL){
            ui->comboBox_type2cellid->setCurrentIndex(val);
        }else{
            ui->comboBox_type2cellid->setCurrentIndex(MAX_CELL);
        }
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_TANK);
        if(val<MAX_CELL){
            ui->comboBox_tankcellid->setCurrentIndex(val);
        }else{
            ui->comboBox_tankcellid->setCurrentIndex(MAX_CELL);
        }
    }catch(...){}
}

void configConductivity::load_type_1_cell()
{
    unsigned int val;
    try{
        settingsAdapter::read_uint(val, CFG_SYS_CELL_ENABLE_POINT_OF_USE);
        if(val<MAX_CELL){
            ui->comboBox_t1_pointofusecellid->setCurrentIndex(val);
        }else{
            ui->comboBox_t1_pointofusecellid->setCurrentIndex(MAX_CELL);
        }
    }catch(...){}
}

void configConductivity::save_type_2_cell()
{
    settingsAdapter::write_uint(ui->comboBox_feedwatecellId->currentIndex(), CFG_SYS_CELL_ENABLE_FEED_WATER);
    settingsAdapter::write_uint(ui->comboBox_revOsmcellid->currentIndex(), CFG_SYS_CELL_ENABLE_REV_OSM);
    settingsAdapter::write_uint(ui->comboBox_type2cellid->currentIndex(), CFG_SYS_CELL_ENABLE_TYPE_2);
    settingsAdapter::write_uint(ui->comboBox_tankcellid->currentIndex(), CFG_SYS_CELL_ENABLE_TANK);
}

void configConductivity::save_type_1_cell()
{
    settingsAdapter::write_uint(ui->comboBox_t1_pointofusecellid->currentIndex(), CFG_SYS_CELL_ENABLE_POINT_OF_USE);
}

void configConductivity::load_cell_constant_config()
{
    try {
        std::map<std::string,std::string> cellConstantMap;
        settingsAdapter::read_map(cellConstantMap, CFG_SYS_CELL_CONSTANT);

        ui->spinBox_feedwatecellId->setValue(std::stof(cellConstantMap[std::to_string(ui->comboBox_feedwatecellId->currentIndex())]));
        ui->spinBox_revOsmcellid->setValue(std::stof(cellConstantMap[std::to_string(ui->comboBox_revOsmcellid->currentIndex())]));
        ui->spinBox_type2cellid->setValue(std::stof(cellConstantMap[std::to_string(ui->comboBox_type2cellid->currentIndex())]));
        ui->spinBox_tankcellid->setValue(std::stof(cellConstantMap[std::to_string(ui->comboBox_tankcellid->currentIndex())]));

        ui->spinBox_pointofusecellid->setValue(std::stof(cellConstantMap[std::to_string(ui->comboBox_t1_pointofusecellid->currentIndex())]));

    }catch(...){}

}

void configConductivity::save_cell_constant_config()
{
    {
        std::map<std::string,std::string> cellConstantMap;
        for(int i=0;i<MAX_CELL;i++){
            cellConstantMap[std::to_string(i)] ="100.0";
        }
        cellConstantMap[std::to_string(ui->comboBox_feedwatecellId->currentIndex())] = std::to_string(ui->spinBox_feedwatecellId->value());
        cellConstantMap[std::to_string(ui->comboBox_revOsmcellid->currentIndex())] =std::to_string(ui->spinBox_revOsmcellid->value());
        cellConstantMap[std::to_string(ui->comboBox_type2cellid->currentIndex())] =std::to_string(ui->spinBox_type2cellid->value());
        cellConstantMap[std::to_string(ui->comboBox_tankcellid->currentIndex())] =std::to_string(ui->spinBox_tankcellid->value());

        cellConstantMap[std::to_string(ui->comboBox_t1_pointofusecellid->currentIndex())] =std::to_string(ui->spinBox_pointofusecellid->value());

        settingsAdapter::write_map(cellConstantMap, CFG_SYS_CELL_CONSTANT);
    }

}

void configConductivity::on_pushButton_setCell_clicked()
{
    save_type_2_cell();

    save_type_1_cell();

    save_cell_constant_config();
}

void configConductivity::on_pushButtonclose_clicked()
{
    close();
}

