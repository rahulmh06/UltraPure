/********************************************************************************
** Form generated from reading UI file 'dashboard.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DASHBOARD_H
#define UI_DASHBOARD_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_dashboard
{
public:
    QWidget *centralwidget;
    QPushButton *pushButtonclose;
    QFrame *frame;
    QVBoxLayout *verticalLayout;
    QPushButton *pushButtonCheckSysInfo;
    QPushButton *pushButtonconfigout;
    QPushButton *pushButtonleakdetector;
    QPushButton *pushButtonleveldetector;
    QPushButton *pushButtonconductivity;
    QPushButton *pushButtontype2sysconfig;
    QPushButton *pushButtonlogenable;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_sysname;
    QPushButton *pushButtonsetsystemname;
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QComboBox *comboBoxportlist;
    QLineEdit *lineEdit_comport;
    QPushButton *pushButtonsetcomport;
    QTextEdit *textEdit_portdata;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *dashboard)
    {
        if (dashboard->objectName().isEmpty())
            dashboard->setObjectName(QString::fromUtf8("dashboard"));
        dashboard->resize(800, 600);
        dashboard->setMaximumSize(QSize(1024, 600));
        centralwidget = new QWidget(dashboard);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        pushButtonclose = new QPushButton(centralwidget);
        pushButtonclose->setObjectName(QString::fromUtf8("pushButtonclose"));
        pushButtonclose->setGeometry(QRect(620, 510, 93, 29));
        frame = new QFrame(centralwidget);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setGeometry(QRect(20, 10, 170, 271));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        verticalLayout = new QVBoxLayout(frame);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        pushButtonCheckSysInfo = new QPushButton(frame);
        pushButtonCheckSysInfo->setObjectName(QString::fromUtf8("pushButtonCheckSysInfo"));

        verticalLayout->addWidget(pushButtonCheckSysInfo);

        pushButtonconfigout = new QPushButton(frame);
        pushButtonconfigout->setObjectName(QString::fromUtf8("pushButtonconfigout"));

        verticalLayout->addWidget(pushButtonconfigout);

        pushButtonleakdetector = new QPushButton(frame);
        pushButtonleakdetector->setObjectName(QString::fromUtf8("pushButtonleakdetector"));

        verticalLayout->addWidget(pushButtonleakdetector);

        pushButtonleveldetector = new QPushButton(frame);
        pushButtonleveldetector->setObjectName(QString::fromUtf8("pushButtonleveldetector"));

        verticalLayout->addWidget(pushButtonleveldetector);

        pushButtonconductivity = new QPushButton(frame);
        pushButtonconductivity->setObjectName(QString::fromUtf8("pushButtonconductivity"));

        verticalLayout->addWidget(pushButtonconductivity);

        pushButtontype2sysconfig = new QPushButton(frame);
        pushButtontype2sysconfig->setObjectName(QString::fromUtf8("pushButtontype2sysconfig"));

        verticalLayout->addWidget(pushButtontype2sysconfig);

        pushButtonlogenable = new QPushButton(frame);
        pushButtonlogenable->setObjectName(QString::fromUtf8("pushButtonlogenable"));

        verticalLayout->addWidget(pushButtonlogenable);

        layoutWidget = new QWidget(centralwidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(210, 70, 541, 31));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_sysname = new QLineEdit(layoutWidget);
        lineEdit_sysname->setObjectName(QString::fromUtf8("lineEdit_sysname"));

        horizontalLayout->addWidget(lineEdit_sysname);

        pushButtonsetsystemname = new QPushButton(layoutWidget);
        pushButtonsetsystemname->setObjectName(QString::fromUtf8("pushButtonsetsystemname"));

        horizontalLayout->addWidget(pushButtonsetsystemname);

        layoutWidget_2 = new QWidget(centralwidget);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(220, 150, 541, 31));
        horizontalLayout_2 = new QHBoxLayout(layoutWidget_2);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label_2 = new QLabel(layoutWidget_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);

        comboBoxportlist = new QComboBox(layoutWidget_2);
        comboBoxportlist->setObjectName(QString::fromUtf8("comboBoxportlist"));

        horizontalLayout_2->addWidget(comboBoxportlist);

        lineEdit_comport = new QLineEdit(layoutWidget_2);
        lineEdit_comport->setObjectName(QString::fromUtf8("lineEdit_comport"));

        horizontalLayout_2->addWidget(lineEdit_comport);

        pushButtonsetcomport = new QPushButton(layoutWidget_2);
        pushButtonsetcomport->setObjectName(QString::fromUtf8("pushButtonsetcomport"));

        horizontalLayout_2->addWidget(pushButtonsetcomport);

        textEdit_portdata = new QTextEdit(centralwidget);
        textEdit_portdata->setObjectName(QString::fromUtf8("textEdit_portdata"));
        textEdit_portdata->setGeometry(QRect(300, 280, 331, 161));
        dashboard->setCentralWidget(centralwidget);
        menubar = new QMenuBar(dashboard);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 26));
        dashboard->setMenuBar(menubar);
        statusbar = new QStatusBar(dashboard);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        dashboard->setStatusBar(statusbar);

        retranslateUi(dashboard);

        QMetaObject::connectSlotsByName(dashboard);
    } // setupUi

    void retranslateUi(QMainWindow *dashboard)
    {
        dashboard->setWindowTitle(QCoreApplication::translate("dashboard", "dashboard", nullptr));
        pushButtonclose->setText(QCoreApplication::translate("dashboard", "Close", nullptr));
        pushButtonCheckSysInfo->setText(QCoreApplication::translate("dashboard", "check sys info", nullptr));
        pushButtonconfigout->setText(QCoreApplication::translate("dashboard", "config digital output", nullptr));
        pushButtonleakdetector->setText(QCoreApplication::translate("dashboard", "config leak detector", nullptr));
        pushButtonleveldetector->setText(QCoreApplication::translate("dashboard", "config level detector", nullptr));
        pushButtonconductivity->setText(QCoreApplication::translate("dashboard", "config conductivity", nullptr));
        pushButtontype2sysconfig->setText(QCoreApplication::translate("dashboard", "config type 2 system", nullptr));
        pushButtonlogenable->setText(QCoreApplication::translate("dashboard", "log enable", nullptr));
        label->setText(QCoreApplication::translate("dashboard", "System Name", nullptr));
        pushButtonsetsystemname->setText(QCoreApplication::translate("dashboard", "Set", nullptr));
        label_2->setText(QCoreApplication::translate("dashboard", "Com Port: ", nullptr));
        pushButtonsetcomport->setText(QCoreApplication::translate("dashboard", "Set", nullptr));
    } // retranslateUi

};

namespace Ui {
    class dashboard: public Ui_dashboard {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DASHBOARD_H
