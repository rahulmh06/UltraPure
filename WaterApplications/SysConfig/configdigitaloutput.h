#ifndef CONFIGDIGITALOUTPUT_H
#define CONFIGDIGITALOUTPUT_H

#include <QDialog>

namespace Ui {
class configDigitalOutput;
}

class configDigitalOutput : public QDialog
{
    Q_OBJECT

public:
    explicit configDigitalOutput(QWidget *parent = nullptr);
    ~configDigitalOutput();

private:
    void init_ui();
    void load_type_1_UV_feedback();
    void save_type_1_UV_feedback();

    void load_type_1_output();
    void save_type_1_output();

    void load_type_2_output();
    void save_type_2_output();

    void load_type_2_variable_output();
    void save_type_2_variable_output();

    void save_output_enable_disable_config();

private slots:
    void on_pushButtonclose_clicked();

    void on_pushButton_setOutput_clicked();

private:
    Ui::configDigitalOutput *ui;

};

#endif // CONFIGDIGITALOUTPUT_H
