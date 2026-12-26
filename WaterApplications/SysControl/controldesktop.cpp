#include "controldesktop.h"
#include "ui_controldesktop.h"

#include "../include/SDIO/iosyscontrol.h"

controlDesktop::controlDesktop(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::controlDesktop)
{
    ui->setupUi(this);
    init_ui();
}

controlDesktop::~controlDesktop()
{
    delete ui;
}

void controlDesktop::init_ui()
{
    ui->label_status->setText("Stand By");
    ui->pushButton_productionControl->setIcon(QIcon(":/icons/play.png"));
}

//------------------------------------------------------

void controlDesktop::production_start()
{
    ui->label_status->setText("Tank Filling");
    ui->pushButton_productionControl->setIcon(QIcon(":/icons/Shut down.png"));
    IOSysControl::set_productionMode("ON");
}

void controlDesktop::production_stop()
{
    ui->label_status->setText("Stand By");
    ui->pushButton_productionControl->setIcon(QIcon(":/icons/play.png"));
    IOSysControl::set_productionMode("OFF");
}

void controlDesktop::on_pushButton_productionControl_clicked()
{
    if(ui->label_status->text() == "Stand By"){
        production_start();
    }else{
        production_stop();
    }
}

void controlDesktop::on_pushButtonclose_clicked()
{
    close();
}


