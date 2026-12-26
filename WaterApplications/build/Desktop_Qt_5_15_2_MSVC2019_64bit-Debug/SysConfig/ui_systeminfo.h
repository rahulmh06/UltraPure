/********************************************************************************
** Form generated from reading UI file 'systeminfo.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SYSTEMINFO_H
#define UI_SYSTEMINFO_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_systeminfo
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *lineEdit_harwareversion;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_4;
    QLineEdit *lineEdit_softwareversion;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QLineEdit *lineEdit_modelno;
    QPushButton *pushButton_setmodelnumber;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLineEdit *lineEdit_serialno;
    QPushButton *pushButton_setserialnumber;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButtonclse;

    void setupUi(QDialog *systeminfo)
    {
        if (systeminfo->objectName().isEmpty())
            systeminfo->setObjectName(QString::fromUtf8("systeminfo"));
        systeminfo->resize(350, 205);
        verticalLayout = new QVBoxLayout(systeminfo);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(systeminfo);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        lineEdit_harwareversion = new QLineEdit(systeminfo);
        lineEdit_harwareversion->setObjectName(QString::fromUtf8("lineEdit_harwareversion"));

        horizontalLayout_3->addWidget(lineEdit_harwareversion);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_4 = new QLabel(systeminfo);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_4->addWidget(label_4);

        lineEdit_softwareversion = new QLineEdit(systeminfo);
        lineEdit_softwareversion->setObjectName(QString::fromUtf8("lineEdit_softwareversion"));

        horizontalLayout_4->addWidget(lineEdit_softwareversion);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label = new QLabel(systeminfo);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        lineEdit_modelno = new QLineEdit(systeminfo);
        lineEdit_modelno->setObjectName(QString::fromUtf8("lineEdit_modelno"));

        horizontalLayout_2->addWidget(lineEdit_modelno);

        pushButton_setmodelnumber = new QPushButton(systeminfo);
        pushButton_setmodelnumber->setObjectName(QString::fromUtf8("pushButton_setmodelnumber"));

        horizontalLayout_2->addWidget(pushButton_setmodelnumber);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_2 = new QLabel(systeminfo);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout->addWidget(label_2);

        lineEdit_serialno = new QLineEdit(systeminfo);
        lineEdit_serialno->setObjectName(QString::fromUtf8("lineEdit_serialno"));

        horizontalLayout->addWidget(lineEdit_serialno);

        pushButton_setserialnumber = new QPushButton(systeminfo);
        pushButton_setserialnumber->setObjectName(QString::fromUtf8("pushButton_setserialnumber"));

        horizontalLayout->addWidget(pushButton_setserialnumber);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer);

        pushButtonclse = new QPushButton(systeminfo);
        pushButtonclse->setObjectName(QString::fromUtf8("pushButtonclse"));

        horizontalLayout_5->addWidget(pushButtonclse);


        verticalLayout->addLayout(horizontalLayout_5);


        retranslateUi(systeminfo);

        QMetaObject::connectSlotsByName(systeminfo);
    } // setupUi

    void retranslateUi(QDialog *systeminfo)
    {
        systeminfo->setWindowTitle(QCoreApplication::translate("systeminfo", "Dialog", nullptr));
        label_3->setText(QCoreApplication::translate("systeminfo", "Hardware version:", nullptr));
        label_4->setText(QCoreApplication::translate("systeminfo", "Software version:", nullptr));
        label->setText(QCoreApplication::translate("systeminfo", "Model No:", nullptr));
        pushButton_setmodelnumber->setText(QCoreApplication::translate("systeminfo", "Set", nullptr));
        label_2->setText(QCoreApplication::translate("systeminfo", "Serial No:", nullptr));
        pushButton_setserialnumber->setText(QCoreApplication::translate("systeminfo", "Set", nullptr));
        pushButtonclse->setText(QCoreApplication::translate("systeminfo", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class systeminfo: public Ui_systeminfo {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SYSTEMINFO_H
