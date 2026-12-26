#ifndef CONTROLDESKTOP_H
#define CONTROLDESKTOP_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class controlDesktop;
}
QT_END_NAMESPACE

class controlDesktop : public QMainWindow
{
    Q_OBJECT

public:
    controlDesktop(QWidget *parent = nullptr);
    ~controlDesktop();

private:
    void production_stop();
    void production_start();
    void init_ui();

private slots:
    void on_pushButtonclose_clicked();

    void on_pushButton_productionControl_clicked();


private:
    Ui::controlDesktop *ui;
};
#endif // CONTROLDESKTOP_H
