#include "systeminfo.h"
#include "customEvents/custom_gui_events.h"
#include "ui_systeminfo.h"

#include "../include/SDIO/iocom.h"
#include "../include/SDIO/iosyscontrol.h"

#include <functional>
#include <QDebug>

systeminfo::systeminfo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::systeminfo)
{
    ui->setupUi(this);
    IOSysControl::register_event_handler("SYSTEMINFO_IO_EVENT", std::bind(&systeminfo::io_event_handler, this, std::placeholders::_1,std::placeholders::_2));
    update_ui();
}

systeminfo::~systeminfo()
{
    qDebug() << "systeminfo destroied";
    IOSysControl::clear_event_handler("SYSTEMINFO_IO_EVENT");
    delete ui;
}

void systeminfo::customEvent(QEvent *event)
{
    if(event == NULL){
        return;
    }

    if (event != NULL && event->type() == EVENT_VERSION_INFO) {
        CMessageVersionInfo*  result_vinfo= static_cast<CMessageVersionInfo*>(event);
        std::string substr = result_vinfo->vInfo_.substr(3, (result_vinfo->vInfo_.size()-4));
        if(result_vinfo->vInfo_.substr(1,2)=="VH"){
            ui->lineEdit_harwareversion->setText(QString::fromStdString(substr));
        }else if(result_vinfo->vInfo_.substr(1,2)=="VS"){
            ui->lineEdit_softwareversion->setText(QString::fromStdString(substr));
        }else if(result_vinfo->vInfo_.substr(1,2)=="VM"){
            ui->lineEdit_modelno->setText(QString::fromStdString(substr));
        }else if(result_vinfo->vInfo_.substr(1,2)=="VN"){
            ui->lineEdit_serialno->setText(QString::fromStdString(substr));
        }
    }
}

void systeminfo::io_event_handler(IOSysControl::IO_EVENT event, std::string info)
{
    QEvent *ui_event = NULL;

    if(event == IOSysControl::IO_EVENT::EVENT_VERSION_INFO){
        ui_event = new CMessageVersionInfo(info);
    }

    if (ui_event){
        QApplication::postEvent(this, ui_event);
    }
}

void systeminfo::update_ui()
{
    IOCom::get_sys_info("VN");
    IOCom::get_sys_info("VM");
    IOCom::get_sys_info("VS");
    IOCom::get_sys_info("VH");
}

void systeminfo::on_pushButton_setmodelnumber_clicked()
{
    IOCom::set_sys_info("VN",ui->lineEdit_serialno->text().toStdString());
}

void systeminfo::on_pushButton_setserialnumber_clicked()
{
    IOCom::set_sys_info("VM",ui->lineEdit_modelno->text().toStdString());
}

void systeminfo::on_pushButtonclse_clicked()
{
    close();
}
