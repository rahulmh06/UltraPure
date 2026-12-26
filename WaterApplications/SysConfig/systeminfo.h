#ifndef SYSTEMINFO_H
#define SYSTEMINFO_H

#include <QDialog>
#include "../include/SDIO/iosyscontrol.h"
namespace Ui {
class systeminfo;
}

class systeminfo : public QDialog
{
    Q_OBJECT

public:
    explicit systeminfo(QWidget *parent = nullptr);
    ~systeminfo();
    void customEvent(QEvent *event);
    void io_event_handler(IOSysControl::IO_EVENT event, std::string info);

private:
    void update_ui();

private slots:
    void on_pushButton_setmodelnumber_clicked();

    void on_pushButton_setserialnumber_clicked();

    void on_pushButtonclse_clicked();

private:
    Ui::systeminfo *ui;
};

#endif // SYSTEMINFO_H
