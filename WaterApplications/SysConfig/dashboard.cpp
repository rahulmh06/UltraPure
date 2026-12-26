#include "dashboard.h"
#include "ui_dashboard.h"

#include <memory>
#include "../include/SDIO/iocom.h"
// #include "../include/SDIO/iosyscontrol.h"
#include "systeminfo.h"
#include "configdigitaloutput.h"
#include "configleakdetector.h"
#include "configleveldetector.h"
#include "configtype2system.h"
#include "configconductivity.h"

#include "logconfig.h"
#include "../include/customEvents/custom_gui_events.h"
#include "../include/configuration.h"
#include "../include/settingsadapter.h"
#include "../include/SDIO/io_settings.h"

#include <QDebug>

std::vector<std::string> split(const std::string& str, const std::string& delimiter) {
    std::string s = str;
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);
    return tokens;
}

dashboard::dashboard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::dashboard)
{
    ui->setupUi(this);
    IOSysControl::register_event_handler("DASHBOARD_IO_EVENT", std::bind(&dashboard::io_event_handler, this, std::placeholders::_1,std::placeholders::_2));

    try{
        // IOSysControl::init();
    }catch(std::exception &e){
        ui->textEdit_portdata->append(QString::fromStdString(e.what()));
        qDebug() << e.what();
    }
    init_ui();
}

dashboard::~dashboard()
{
    IOSysControl::clear_event_handler("DASHBOARD_IO_EVENT");
    // IOSysControl::finish();
    delete ui;
}

void dashboard::init_ui()
{
    try{
        std::string str;
        settingsAdapter::read_string(str,CFG_SYS_NAME);
        ui->lineEdit_sysname->setText(QString::fromStdString(str));

        settingsAdapter::read_string(str, CFG_IO_DEF_SETTINGS_PORT_ID);
        ui->lineEdit_comport->setText(QString::fromStdString(str));
    }catch(...){
    }

    std::string ports;
    IOCom::get_port_list(ports);
    std::vector<std::string>portlist = split(ports,"\r");
    ui->comboBoxportlist->clear();
    for(auto &port :portlist){
        if(!port.empty()){
            ui->comboBoxportlist->addItem(QString::fromStdString(port));
        }
    }
    ui->comboBoxportlist->addItem("Select...");
    ui->comboBoxportlist->setCurrentText("Select...");
}

void dashboard::customEvent(QEvent *event)
{
    if(event == NULL){
        return;
    }

    if (event != NULL && event->type() == EVENT_IO_CONNECTED) {
        CMessageIOConnected*  ioConnected= static_cast<CMessageIOConnected*>(event);
        ui->textEdit_portdata->append(QString::fromStdString(ioConnected->info_));
    }else if (event != NULL && event->type() == EVENT_IO_DISCONNECTED) {
        CMessageIODisconnected*  ioDisConnected= static_cast<CMessageIODisconnected*>(event);
        ui->textEdit_portdata->append(QString::fromStdString(ioDisConnected->info_));
    }

}

void dashboard::io_event_handler(IOSysControl::IO_EVENT event, std::string info)
{
    QEvent *ui_event = NULL;

    if(event == IOSysControl::IO_EVENT::EVENT_CONNECTED){
        ui_event = new CMessageIOConnected(info);
    }else if(event == IOSysControl::IO_EVENT::EVENT_DISCONNECTED){
        ui_event = new CMessageIODisconnected(info);
    }/*else if(event == IOSysControl::IO_EVENT::LEAK_ALARM){
        ui_event = new CMessageLeakAlarmInterrupt(info);
     }*/

    if (ui_event){
        QApplication::postEvent(this, ui_event);
    }
}


void dashboard::on_pushButtonCheckSysInfo_clicked()
{
    std::unique_ptr<systeminfo> sysinfo = std::unique_ptr<systeminfo>(new systeminfo());
    sysinfo->exec();
}

void dashboard::on_pushButtonconfigout_clicked()
{
    std::unique_ptr<configDigitalOutput> confDigiOut = std::unique_ptr<configDigitalOutput>(new configDigitalOutput());
    confDigiOut->exec();
}

void dashboard::on_pushButtonclose_clicked()
{
    close();
}

void dashboard::on_pushButtonleakdetector_clicked()
{
    std::unique_ptr<configleakdetector> confLeakDetect = std::unique_ptr<configleakdetector>(new configleakdetector());
    confLeakDetect->exec();
}

void dashboard::on_pushButtonleveldetector_clicked()
{
    std::unique_ptr<configleveldetector> confLevelDetect = std::unique_ptr<configleveldetector>(new configleveldetector());
    confLevelDetect->exec();
}

void dashboard::on_pushButtonsetsystemname_clicked()
{
    settingsAdapter::write_string(ui->lineEdit_sysname->text().toStdString(),CFG_SYS_NAME);
}

void dashboard::on_pushButtontype2sysconfig_clicked()
{
    std::unique_ptr<configtype2system> type2sysconfig = std::unique_ptr<configtype2system>(new configtype2system());
    type2sysconfig->exec();
}

void dashboard::on_pushButtonsetcomport_clicked()
{
    std::string port;
    port = ui->comboBoxportlist->currentText().toStdString();
    settingsAdapter::write_string(port, CFG_IO_DEF_SETTINGS_PORT_ID);
    ui->lineEdit_comport->setText(QString::fromStdString(port));
}

void dashboard::on_pushButtonlogenable_clicked()
{
    std::unique_ptr<logConfig> logConfiguration = std::unique_ptr<logConfig>(new logConfig());
    logConfiguration->exec();
}

// CSDIO::instance_.register_event_handler("DASHBOARD_IO_EVENT", boost::bind(&Dashboard::io_event_handler, this, boost::placeholders::_1));
// CSDIO::instance_.clear_event_handler("DASHBOARD_IO_EVENT");

// void dashboard::io_event_handler(CSDIO::IO_CONNECTION_STATUS status)
// {
//     QEvent *ui_event = NULL;

//     if (status == CSDIO::DISCONNECTED)
//     {
//         ui_event = new CMessageIODisconnected();
//     }
//     else if (status == CSDIO::CONNECTED)
//     {
//         ui_event = new CMessageIOConnected();
//     }
//     if (ui_event){
//         QApplication::postEvent(this, ui_event);
//     }
// }

void dashboard::on_pushButtonconductivity_clicked()
{
    std::unique_ptr<configConductivity> confConductivity = std::unique_ptr<configConductivity>(new configConductivity());
    confConductivity->exec();
}

