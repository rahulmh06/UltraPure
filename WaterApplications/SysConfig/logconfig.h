#ifndef LOGCONFIG_H
#define LOGCONFIG_H

#include <QDialog>

namespace Ui {
class logConfig;
}

class logConfig : public QDialog
{
    Q_OBJECT

public:
    explicit logConfig(QWidget *parent = nullptr);
    ~logConfig();

private:
    void init_ui();

private slots:
    void on_pushButtonapply_clicked();

    void on_pushButton_close_clicked();

private:
    Ui::logConfig *ui;
};

#endif // LOGCONFIG_H
