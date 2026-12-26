/********************************************************************************
** Form generated from reading UI file 'logconfig.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGCONFIG_H
#define UI_LOGCONFIG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_logConfig
{
public:
    QVBoxLayout *verticalLayout;
    QCheckBox *checkBoxlogcommunication;
    QCheckBox *checkBox_enableheartbeat;
    QCheckBox *checkBox_logheartbeat;
    QCheckBox *checkBox_replyheartbeat;
    QPushButton *pushButtonapply;
    QPushButton *pushButton_close;

    void setupUi(QDialog *logConfig)
    {
        if (logConfig->objectName().isEmpty())
            logConfig->setObjectName(QString::fromUtf8("logConfig"));
        logConfig->resize(222, 211);
        verticalLayout = new QVBoxLayout(logConfig);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        checkBoxlogcommunication = new QCheckBox(logConfig);
        checkBoxlogcommunication->setObjectName(QString::fromUtf8("checkBoxlogcommunication"));

        verticalLayout->addWidget(checkBoxlogcommunication);

        checkBox_enableheartbeat = new QCheckBox(logConfig);
        checkBox_enableheartbeat->setObjectName(QString::fromUtf8("checkBox_enableheartbeat"));

        verticalLayout->addWidget(checkBox_enableheartbeat);

        checkBox_logheartbeat = new QCheckBox(logConfig);
        checkBox_logheartbeat->setObjectName(QString::fromUtf8("checkBox_logheartbeat"));

        verticalLayout->addWidget(checkBox_logheartbeat);

        checkBox_replyheartbeat = new QCheckBox(logConfig);
        checkBox_replyheartbeat->setObjectName(QString::fromUtf8("checkBox_replyheartbeat"));

        verticalLayout->addWidget(checkBox_replyheartbeat);

        pushButtonapply = new QPushButton(logConfig);
        pushButtonapply->setObjectName(QString::fromUtf8("pushButtonapply"));

        verticalLayout->addWidget(pushButtonapply);

        pushButton_close = new QPushButton(logConfig);
        pushButton_close->setObjectName(QString::fromUtf8("pushButton_close"));

        verticalLayout->addWidget(pushButton_close);


        retranslateUi(logConfig);

        QMetaObject::connectSlotsByName(logConfig);
    } // setupUi

    void retranslateUi(QDialog *logConfig)
    {
        logConfig->setWindowTitle(QCoreApplication::translate("logConfig", "Dialog", nullptr));
        checkBoxlogcommunication->setText(QCoreApplication::translate("logConfig", "Log serial Communication", nullptr));
        checkBox_enableheartbeat->setText(QCoreApplication::translate("logConfig", "Enable Heartbeat", nullptr));
        checkBox_logheartbeat->setText(QCoreApplication::translate("logConfig", "Log heartbeat", nullptr));
        checkBox_replyheartbeat->setText(QCoreApplication::translate("logConfig", "Reply heartbeat", nullptr));
        pushButtonapply->setText(QCoreApplication::translate("logConfig", "Apply", nullptr));
        pushButton_close->setText(QCoreApplication::translate("logConfig", "close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class logConfig: public Ui_logConfig {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGCONFIG_H
