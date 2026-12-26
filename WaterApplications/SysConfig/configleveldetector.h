#ifndef CONFIGLEVELDETECTOR_H
#define CONFIGLEVELDETECTOR_H

#include <QDialog>

namespace Ui {
class configleveldetector;
}

class configleveldetector : public QDialog
{
    Q_OBJECT

public:
    explicit configleveldetector(QWidget *parent = nullptr);
    ~configleveldetector();


private:
    void init_ui();

    void load_level_enable();
    void save_level_enable();

    void load_level_calibration();
    void save_level_calibration();

    void load_level_setpoints();
    void save_level_setpoints();

    // void load_level_device_settings();
    // void save_level_device_settings();
    // void enable_level_device_settings();

    // void enable_level_calibration();

    // void enable_level_setpoints();

private slots:
    void on_pushButtonclose_clicked();

    void on_pushButton_empty_clicked();

    void on_pushButton_full_clicked();

    void on_pushButton_enablelevel_clicked();

    void on_pushButton_minmaxstart_clicked();

private:
    Ui::configleveldetector *ui;
};

#endif // CONFIGLEVELDETECTOR_H
