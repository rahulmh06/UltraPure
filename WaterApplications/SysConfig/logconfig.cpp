#include "logconfig.h"
#include "ui_logconfig.h"
#include "../include/SDIO/io_settings.h"
#include "../include/settingsadapter.h"

logConfig::logConfig(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::logConfig)
{
    ui->setupUi(this);
    init_ui();
}

logConfig::~logConfig()
{
    delete ui;
}

void logConfig::init_ui()
{
    try{
        bool val;
        settingsAdapter::read_bool(val, CFG_IO_LOG_COMMUNICATION);
        ui->checkBoxlogcommunication->setChecked(val);
        settingsAdapter::read_bool(val, CFG_IO_HEARTBEAT);
        ui->checkBox_enableheartbeat->setChecked(val);
        settingsAdapter::read_bool(val, CFG_IO_LOG_HEARTBEAT);
        ui->checkBox_logheartbeat->setChecked(val);
        settingsAdapter::read_bool(val, CFG_IO_REPLY_HEARTBEAT);
        ui->checkBox_replyheartbeat->setChecked(val);
    }catch(...){}
}

void logConfig::on_pushButtonapply_clicked()
{
    settingsAdapter::write_bool(ui->checkBoxlogcommunication->isChecked(), CFG_IO_LOG_COMMUNICATION);
    settingsAdapter::write_bool(ui->checkBox_enableheartbeat->isChecked(), CFG_IO_HEARTBEAT);
    settingsAdapter::write_bool(ui->checkBox_logheartbeat->isChecked(), CFG_IO_LOG_HEARTBEAT);
    settingsAdapter::write_bool(ui->checkBox_replyheartbeat->isChecked(), CFG_IO_REPLY_HEARTBEAT);
}

void logConfig::on_pushButton_close_clicked()
{
    close();
}

