/********************************************************************************
** Form generated from reading UI file 'configleakdetector.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGLEAKDETECTOR_H
#define UI_CONFIGLEAKDETECTOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_configleakdetector
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QCheckBox *checkBox_enable_leak1;
    QCheckBox *checkBox_enable_leak2;
    QPushButton *pushButton_enableLeak;
    QPushButton *pushButtonclose;

    void setupUi(QDialog *configleakdetector)
    {
        if (configleakdetector->objectName().isEmpty())
            configleakdetector->setObjectName(QString::fromUtf8("configleakdetector"));
        configleakdetector->resize(154, 187);
        verticalLayout = new QVBoxLayout(configleakdetector);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label = new QLabel(configleakdetector);
        label->setObjectName(QString::fromUtf8("label"));

        verticalLayout->addWidget(label);

        checkBox_enable_leak1 = new QCheckBox(configleakdetector);
        checkBox_enable_leak1->setObjectName(QString::fromUtf8("checkBox_enable_leak1"));

        verticalLayout->addWidget(checkBox_enable_leak1);

        checkBox_enable_leak2 = new QCheckBox(configleakdetector);
        checkBox_enable_leak2->setObjectName(QString::fromUtf8("checkBox_enable_leak2"));

        verticalLayout->addWidget(checkBox_enable_leak2);

        pushButton_enableLeak = new QPushButton(configleakdetector);
        pushButton_enableLeak->setObjectName(QString::fromUtf8("pushButton_enableLeak"));
        pushButton_enableLeak->setMinimumSize(QSize(0, 40));

        verticalLayout->addWidget(pushButton_enableLeak);

        pushButtonclose = new QPushButton(configleakdetector);
        pushButtonclose->setObjectName(QString::fromUtf8("pushButtonclose"));

        verticalLayout->addWidget(pushButtonclose);


        retranslateUi(configleakdetector);

        QMetaObject::connectSlotsByName(configleakdetector);
    } // setupUi

    void retranslateUi(QDialog *configleakdetector)
    {
        configleakdetector->setWindowTitle(QCoreApplication::translate("configleakdetector", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("configleakdetector", "enable leakdetector", nullptr));
        checkBox_enable_leak1->setText(QCoreApplication::translate("configleakdetector", "leak 1", nullptr));
        checkBox_enable_leak2->setText(QCoreApplication::translate("configleakdetector", "leak 2", nullptr));
        pushButton_enableLeak->setText(QCoreApplication::translate("configleakdetector", "Set", nullptr));
        pushButtonclose->setText(QCoreApplication::translate("configleakdetector", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configleakdetector: public Ui_configleakdetector {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGLEAKDETECTOR_H
