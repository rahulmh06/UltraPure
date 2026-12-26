#ifndef CONFIGLEAKDETECTOR_H
#define CONFIGLEAKDETECTOR_H

#include <QDialog>

namespace Ui {
class configleakdetector;
}

class configleakdetector : public QDialog
{
    Q_OBJECT

public:
    explicit configleakdetector(QWidget *parent = nullptr);
    ~configleakdetector();

private:
    void load_leak_detector();
    void save_leak_detector();
    // void enable_leak_detector();

private slots:
    void on_pushButtonclose_clicked();

    void on_pushButton_enableLeak_clicked();

private:
    Ui::configleakdetector *ui;
};

#endif // CONFIGLEAKDETECTOR_H
