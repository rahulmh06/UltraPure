#ifndef CONFIGCONDUCTIVITY_H
#define CONFIGCONDUCTIVITY_H

#include <QDialog>
// #include "../include/SDIO/iosyscontrol.h"

namespace Ui {
class configConductivity;
}

class configConductivity : public QDialog
{
    Q_OBJECT

public:
    explicit configConductivity(QWidget *parent = nullptr);
    ~configConductivity();
    // void customEvent(QEvent *event);
    // void io_event_handler(IOSysControl::IO_EVENT event, std::string info);

private:
    void init_ui();

    void load_type_2_cell();
    void save_type_2_cell();

    void load_type_1_cell();
    void save_type_1_cell();

    void load_cell_constant_config();
    void save_cell_constant_config();

private slots:
    void on_pushButton_setCell_clicked();

    void on_pushButtonclose_clicked();

private:
    Ui::configConductivity *ui;
};

#endif // CONFIGCONDUCTIVITY_H
