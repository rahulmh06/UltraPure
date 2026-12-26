#ifndef CONFIGTYPE2SYSTEM_H
#define CONFIGTYPE2SYSTEM_H

#include <QDialog>

namespace Ui {
class configtype2system;
}

class configtype2system : public QDialog
{
    Q_OBJECT
private:
    void init_ui();

    void load_type_2_system();
    void save_type_2_system();
    // void enable_type_2_system();

    void load_type_2_timings();
    void save_type_2_timings();

    void load_type_2_flowmeter();
    void save_type_2_flowmeter();

    void load_flowMeterPulses();
    void save_flowMeterPulses();

    void load_type_2_input();
    void save_type_2_input();
    // void enable_type_2_input();

    void load_type_2_pressureSensor();
    void save_type_2_pressureSensor();


public:
    explicit configtype2system(QWidget *parent = nullptr);
    ~configtype2system();

private slots:
    void on_pushButton_initializetype2syatem_2_clicked();

    void on_pushButton_set_t2_system_2_clicked();

    void on_pushButtonclose_clicked();

private:
    Ui::configtype2system *ui;
};

#endif // CONFIGTYPE2SYSTEM_H
