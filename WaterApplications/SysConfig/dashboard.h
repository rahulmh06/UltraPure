#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <QMainWindow>
#include "../include/SDIO/iosyscontrol.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class dashboard;
}
QT_END_NAMESPACE

class dashboard : public QMainWindow
{
    Q_OBJECT

public:
    dashboard(QWidget *parent = nullptr);
    ~dashboard();
    void customEvent(QEvent *event);
    void io_event_handler(IOSysControl::IO_EVENT event, std::string info);

private:
    void init_ui();

private slots:
    void on_pushButtonCheckSysInfo_clicked();

    void on_pushButtonconfigout_clicked();

    void on_pushButtonclose_clicked();

    void on_pushButtonleakdetector_clicked();

    void on_pushButtonleveldetector_clicked();

    void on_pushButtonsetsystemname_clicked();

    void on_pushButtontype2sysconfig_clicked();

    void on_pushButtonsetcomport_clicked();

    void on_pushButtonlogenable_clicked();

    void on_pushButtonconductivity_clicked();

private:
    Ui::dashboard *ui;
};
#endif // DASHBOARD_H
