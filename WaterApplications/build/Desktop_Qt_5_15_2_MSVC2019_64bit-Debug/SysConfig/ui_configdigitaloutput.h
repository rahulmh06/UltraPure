/********************************************************************************
** Form generated from reading UI file 'configdigitaloutput.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGDIGITALOUTPUT_H
#define UI_CONFIGDIGITALOUTPUT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_configDigitalOutput
{
public:
    QGridLayout *gridLayout;
    QFrame *frame_type2;
    QVBoxLayout *verticalLayout_5;
    QLabel *label;
    QHBoxLayout *horizontalLayout;
    QLabel *label_4;
    QComboBox *comboBox_feedwaterpumpId;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_5;
    QComboBox *comboBox_feedwatervalveid;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_6;
    QComboBox *comboBox_ropumpid;
    QSpinBox *spinBox_roPercentOn;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_7;
    QComboBox *comboBox_rinsingvalveid;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_8;
    QComboBox *comboBox_diversionvalveid;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_9;
    QComboBox *comboBox_permiatevalveid;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_10;
    QComboBox *comboBox_edioutid;
    QHBoxLayout *horizontalLayout_18;
    QLabel *label_20;
    QComboBox *comboBox_ediCurrent;
    QSpinBox *spinBox_EDIPercentCurrent;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_18;
    QComboBox *comboBox_recirculationPump;
    QHBoxLayout *horizontalLayout_17;
    QLabel *label_19;
    QComboBox *comboBox_recirculationValve;
    QFrame *frame_type1;
    QVBoxLayout *verticalLayout;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_11;
    QComboBox *comboBox_t1_tankPump_id;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_13;
    QComboBox *comboBox_t1_feedwaterValve_id;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_12;
    QComboBox *comboBox_t1_ultrapurePump_id;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_14;
    QComboBox *comboBox_t1_rinsingvalve_id;
    QHBoxLayout *horizontalLayout_13;
    QLabel *label_16;
    QComboBox *comboBox_productionValve_id;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_15;
    QComboBox *comboBox_t1_uvLight_id;
    QHBoxLayout *horizontalLayout_14;
    QLabel *label_17;
    QComboBox *comboBox_t1_uvfeedbackid;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_15;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_setOutput;
    QPushButton *pushButtonclose;

    void setupUi(QDialog *configDigitalOutput)
    {
        if (configDigitalOutput->objectName().isEmpty())
            configDigitalOutput->setObjectName(QString::fromUtf8("configDigitalOutput"));
        configDigitalOutput->resize(861, 605);
        gridLayout = new QGridLayout(configDigitalOutput);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        frame_type2 = new QFrame(configDigitalOutput);
        frame_type2->setObjectName(QString::fromUtf8("frame_type2"));
        frame_type2->setFrameShape(QFrame::StyledPanel);
        frame_type2->setFrameShadow(QFrame::Raised);
        verticalLayout_5 = new QVBoxLayout(frame_type2);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        label = new QLabel(frame_type2);
        label->setObjectName(QString::fromUtf8("label"));

        verticalLayout_5->addWidget(label);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_4 = new QLabel(frame_type2);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout->addWidget(label_4);

        comboBox_feedwaterpumpId = new QComboBox(frame_type2);
        comboBox_feedwaterpumpId->setObjectName(QString::fromUtf8("comboBox_feedwaterpumpId"));
        comboBox_feedwaterpumpId->setMinimumSize(QSize(200, 40));

        horizontalLayout->addWidget(comboBox_feedwaterpumpId);


        verticalLayout_5->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_5 = new QLabel(frame_type2);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_2->addWidget(label_5);

        comboBox_feedwatervalveid = new QComboBox(frame_type2);
        comboBox_feedwatervalveid->setObjectName(QString::fromUtf8("comboBox_feedwatervalveid"));
        comboBox_feedwatervalveid->setMinimumSize(QSize(200, 40));

        horizontalLayout_2->addWidget(comboBox_feedwatervalveid);


        verticalLayout_5->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_6 = new QLabel(frame_type2);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_3->addWidget(label_6);

        comboBox_ropumpid = new QComboBox(frame_type2);
        comboBox_ropumpid->setObjectName(QString::fromUtf8("comboBox_ropumpid"));
        comboBox_ropumpid->setMinimumSize(QSize(200, 40));

        horizontalLayout_3->addWidget(comboBox_ropumpid);

        spinBox_roPercentOn = new QSpinBox(frame_type2);
        spinBox_roPercentOn->setObjectName(QString::fromUtf8("spinBox_roPercentOn"));
        spinBox_roPercentOn->setMinimumSize(QSize(0, 40));
        spinBox_roPercentOn->setMaximum(1000);

        horizontalLayout_3->addWidget(spinBox_roPercentOn);


        verticalLayout_5->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_7 = new QLabel(frame_type2);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_4->addWidget(label_7);

        comboBox_rinsingvalveid = new QComboBox(frame_type2);
        comboBox_rinsingvalveid->setObjectName(QString::fromUtf8("comboBox_rinsingvalveid"));
        comboBox_rinsingvalveid->setMinimumSize(QSize(200, 40));

        horizontalLayout_4->addWidget(comboBox_rinsingvalveid);


        verticalLayout_5->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_8 = new QLabel(frame_type2);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_5->addWidget(label_8);

        comboBox_diversionvalveid = new QComboBox(frame_type2);
        comboBox_diversionvalveid->setObjectName(QString::fromUtf8("comboBox_diversionvalveid"));
        comboBox_diversionvalveid->setMinimumSize(QSize(200, 40));

        horizontalLayout_5->addWidget(comboBox_diversionvalveid);


        verticalLayout_5->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_9 = new QLabel(frame_type2);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_6->addWidget(label_9);

        comboBox_permiatevalveid = new QComboBox(frame_type2);
        comboBox_permiatevalveid->setObjectName(QString::fromUtf8("comboBox_permiatevalveid"));
        comboBox_permiatevalveid->setMinimumSize(QSize(200, 40));

        horizontalLayout_6->addWidget(comboBox_permiatevalveid);


        verticalLayout_5->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_10 = new QLabel(frame_type2);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        horizontalLayout_7->addWidget(label_10);

        comboBox_edioutid = new QComboBox(frame_type2);
        comboBox_edioutid->setObjectName(QString::fromUtf8("comboBox_edioutid"));
        comboBox_edioutid->setMinimumSize(QSize(200, 40));

        horizontalLayout_7->addWidget(comboBox_edioutid);


        verticalLayout_5->addLayout(horizontalLayout_7);

        horizontalLayout_18 = new QHBoxLayout();
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        label_20 = new QLabel(frame_type2);
        label_20->setObjectName(QString::fromUtf8("label_20"));

        horizontalLayout_18->addWidget(label_20);

        comboBox_ediCurrent = new QComboBox(frame_type2);
        comboBox_ediCurrent->setObjectName(QString::fromUtf8("comboBox_ediCurrent"));
        comboBox_ediCurrent->setMinimumSize(QSize(200, 40));

        horizontalLayout_18->addWidget(comboBox_ediCurrent);

        spinBox_EDIPercentCurrent = new QSpinBox(frame_type2);
        spinBox_EDIPercentCurrent->setObjectName(QString::fromUtf8("spinBox_EDIPercentCurrent"));
        spinBox_EDIPercentCurrent->setMinimumSize(QSize(0, 40));
        spinBox_EDIPercentCurrent->setMaximum(1000);

        horizontalLayout_18->addWidget(spinBox_EDIPercentCurrent);


        verticalLayout_5->addLayout(horizontalLayout_18);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        label_18 = new QLabel(frame_type2);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        horizontalLayout_16->addWidget(label_18);

        comboBox_recirculationPump = new QComboBox(frame_type2);
        comboBox_recirculationPump->setObjectName(QString::fromUtf8("comboBox_recirculationPump"));
        comboBox_recirculationPump->setMinimumSize(QSize(200, 40));

        horizontalLayout_16->addWidget(comboBox_recirculationPump);


        verticalLayout_5->addLayout(horizontalLayout_16);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        label_19 = new QLabel(frame_type2);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        horizontalLayout_17->addWidget(label_19);

        comboBox_recirculationValve = new QComboBox(frame_type2);
        comboBox_recirculationValve->setObjectName(QString::fromUtf8("comboBox_recirculationValve"));
        comboBox_recirculationValve->setMinimumSize(QSize(200, 40));

        horizontalLayout_17->addWidget(comboBox_recirculationValve);


        verticalLayout_5->addLayout(horizontalLayout_17);


        gridLayout->addWidget(frame_type2, 0, 0, 1, 1);

        frame_type1 = new QFrame(configDigitalOutput);
        frame_type1->setObjectName(QString::fromUtf8("frame_type1"));
        frame_type1->setFrameShape(QFrame::StyledPanel);
        frame_type1->setFrameShadow(QFrame::Raised);
        verticalLayout = new QVBoxLayout(frame_type1);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label_3 = new QLabel(frame_type1);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        verticalLayout->addWidget(label_3);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_11 = new QLabel(frame_type1);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        horizontalLayout_8->addWidget(label_11);

        comboBox_t1_tankPump_id = new QComboBox(frame_type1);
        comboBox_t1_tankPump_id->setObjectName(QString::fromUtf8("comboBox_t1_tankPump_id"));
        comboBox_t1_tankPump_id->setMinimumSize(QSize(200, 40));

        horizontalLayout_8->addWidget(comboBox_t1_tankPump_id);


        verticalLayout->addLayout(horizontalLayout_8);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_13 = new QLabel(frame_type1);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        horizontalLayout_9->addWidget(label_13);

        comboBox_t1_feedwaterValve_id = new QComboBox(frame_type1);
        comboBox_t1_feedwaterValve_id->setObjectName(QString::fromUtf8("comboBox_t1_feedwaterValve_id"));
        comboBox_t1_feedwaterValve_id->setMinimumSize(QSize(200, 40));

        horizontalLayout_9->addWidget(comboBox_t1_feedwaterValve_id);


        verticalLayout->addLayout(horizontalLayout_9);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        label_12 = new QLabel(frame_type1);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_10->addWidget(label_12);

        comboBox_t1_ultrapurePump_id = new QComboBox(frame_type1);
        comboBox_t1_ultrapurePump_id->setObjectName(QString::fromUtf8("comboBox_t1_ultrapurePump_id"));
        comboBox_t1_ultrapurePump_id->setMinimumSize(QSize(200, 40));

        horizontalLayout_10->addWidget(comboBox_t1_ultrapurePump_id);


        verticalLayout->addLayout(horizontalLayout_10);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_14 = new QLabel(frame_type1);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        horizontalLayout_12->addWidget(label_14);

        comboBox_t1_rinsingvalve_id = new QComboBox(frame_type1);
        comboBox_t1_rinsingvalve_id->setObjectName(QString::fromUtf8("comboBox_t1_rinsingvalve_id"));
        comboBox_t1_rinsingvalve_id->setMinimumSize(QSize(200, 40));

        horizontalLayout_12->addWidget(comboBox_t1_rinsingvalve_id);


        verticalLayout->addLayout(horizontalLayout_12);

        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        label_16 = new QLabel(frame_type1);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        horizontalLayout_13->addWidget(label_16);

        comboBox_productionValve_id = new QComboBox(frame_type1);
        comboBox_productionValve_id->setObjectName(QString::fromUtf8("comboBox_productionValve_id"));
        comboBox_productionValve_id->setMinimumSize(QSize(200, 40));

        horizontalLayout_13->addWidget(comboBox_productionValve_id);


        verticalLayout->addLayout(horizontalLayout_13);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        label_15 = new QLabel(frame_type1);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        horizontalLayout_11->addWidget(label_15);

        comboBox_t1_uvLight_id = new QComboBox(frame_type1);
        comboBox_t1_uvLight_id->setObjectName(QString::fromUtf8("comboBox_t1_uvLight_id"));
        comboBox_t1_uvLight_id->setMinimumSize(QSize(200, 40));

        horizontalLayout_11->addWidget(comboBox_t1_uvLight_id);


        verticalLayout->addLayout(horizontalLayout_11);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        label_17 = new QLabel(frame_type1);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        horizontalLayout_14->addWidget(label_17);

        comboBox_t1_uvfeedbackid = new QComboBox(frame_type1);
        comboBox_t1_uvfeedbackid->setObjectName(QString::fromUtf8("comboBox_t1_uvfeedbackid"));
        comboBox_t1_uvfeedbackid->setMinimumSize(QSize(200, 40));

        horizontalLayout_14->addWidget(comboBox_t1_uvfeedbackid);


        verticalLayout->addLayout(horizontalLayout_14);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        gridLayout->addWidget(frame_type1, 0, 1, 1, 1);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(horizontalSpacer);

        pushButton_setOutput = new QPushButton(configDigitalOutput);
        pushButton_setOutput->setObjectName(QString::fromUtf8("pushButton_setOutput"));
        pushButton_setOutput->setMinimumSize(QSize(0, 40));

        horizontalLayout_15->addWidget(pushButton_setOutput);

        pushButtonclose = new QPushButton(configDigitalOutput);
        pushButtonclose->setObjectName(QString::fromUtf8("pushButtonclose"));

        horizontalLayout_15->addWidget(pushButtonclose);


        gridLayout->addLayout(horizontalLayout_15, 1, 0, 1, 2);


        retranslateUi(configDigitalOutput);

        QMetaObject::connectSlotsByName(configDigitalOutput);
    } // setupUi

    void retranslateUi(QDialog *configDigitalOutput)
    {
        configDigitalOutput->setWindowTitle(QCoreApplication::translate("configDigitalOutput", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("configDigitalOutput", "Type 2 :", nullptr));
        label_4->setText(QCoreApplication::translate("configDigitalOutput", "T2-Feedwater Pressure Pump", nullptr));
        label_5->setText(QCoreApplication::translate("configDigitalOutput", "T2-Feedwater Valve", nullptr));
        label_6->setText(QCoreApplication::translate("configDigitalOutput", "T2-RO Pump", nullptr));
        label_7->setText(QCoreApplication::translate("configDigitalOutput", "T2-Rinsing Valve", nullptr));
        label_8->setText(QCoreApplication::translate("configDigitalOutput", "T2-Diversion Valve", nullptr));
        label_9->setText(QCoreApplication::translate("configDigitalOutput", "T2-Permeate Valve", nullptr));
        label_10->setText(QCoreApplication::translate("configDigitalOutput", "T2-EDI Valve", nullptr));
        label_20->setText(QCoreApplication::translate("configDigitalOutput", "T2-EDI Current", nullptr));
        label_18->setText(QCoreApplication::translate("configDigitalOutput", "T2-Recirculation Pump", nullptr));
        label_19->setText(QCoreApplication::translate("configDigitalOutput", "T2-Recirculation Valve", nullptr));
        label_3->setText(QCoreApplication::translate("configDigitalOutput", "Type 1 :", nullptr));
        label_11->setText(QCoreApplication::translate("configDigitalOutput", "T1-TANK Pump 48", nullptr));
        label_13->setText(QCoreApplication::translate("configDigitalOutput", "T1-Feedwater Valve", nullptr));
        label_12->setText(QCoreApplication::translate("configDigitalOutput", "T1-Ultra Pure Pump", nullptr));
        label_14->setText(QCoreApplication::translate("configDigitalOutput", "T1-Rinsing Valve", nullptr));
        label_16->setText(QCoreApplication::translate("configDigitalOutput", "T1-Product Solenoid Valve", nullptr));
        label_15->setText(QCoreApplication::translate("configDigitalOutput", "T1-UV light", nullptr));
        label_17->setText(QCoreApplication::translate("configDigitalOutput", "T1-UV feedback", nullptr));
        pushButton_setOutput->setText(QCoreApplication::translate("configDigitalOutput", "Set", nullptr));
        pushButtonclose->setText(QCoreApplication::translate("configDigitalOutput", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configDigitalOutput: public Ui_configDigitalOutput {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGDIGITALOUTPUT_H
