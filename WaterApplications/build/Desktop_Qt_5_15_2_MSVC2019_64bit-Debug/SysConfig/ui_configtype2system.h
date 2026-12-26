/********************************************************************************
** Form generated from reading UI file 'configtype2system.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGTYPE2SYSTEM_H
#define UI_CONFIGTYPE2SYSTEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>

QT_BEGIN_NAMESPACE

class Ui_configtype2system
{
public:
    QGridLayout *gridLayout_3;
    QFrame *frame_14;
    QGridLayout *gridLayout_13;
    QComboBox *comboBox_feedwaterpressuresensorid_2;
    QLabel *label_43;
    QLabel *label_51;
    QFrame *frame;
    QHBoxLayout *horizontalLayout_4;
    QCheckBox *checkBox_type2_system_control_2;
    QPushButton *pushButton_set_t2_system_2;
    QFrame *frame_17;
    QGridLayout *gridLayout_2;
    QLabel *label_54;
    QLabel *label_55;
    QLabel *label_56;
    QSpinBox *spinBox_minPressure;
    QLabel *label_57;
    QSpinBox *spinBox_maxPressure;
    QLabel *label_58;
    QSpinBox *spinBox_safeSystemOffPressure;
    QComboBox *comboBox_pressuresensor;
    QFrame *frame_15;
    QGridLayout *gridLayout;
    QSpinBox *spinBox_rinsingOnTime_2;
    QLabel *label_45;
    QLabel *label_48;
    QSpinBox *spinBox_DiversionOffTime_2;
    QLabel *label_44;
    QLabel *label_47;
    QLabel *label_46;
    QSpinBox *spinBox_recerculationOnTime;
    QSpinBox *spinBox_recerculationOffTime;
    QSpinBox *spinBox_diversionOnTime_2;
    QLabel *label_49;
    QSpinBox *spinBox_pressureBulidTime_2;
    QLabel *label_50;
    QFrame *frame_16;
    QGridLayout *gridLayout_4;
    QSpinBox *spinBox_overFlowPulses;
    QLabel *label_60;
    QLabel *label_59;
    QLabel *label_53;
    QComboBox *comboBox_flowmeter;
    QSpinBox *spinBox_underFlowPulses;
    QLabel *label_52;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *pushButton_initializetype2syatem_2;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *pushButtonclose;

    void setupUi(QDialog *configtype2system)
    {
        if (configtype2system->objectName().isEmpty())
            configtype2system->setObjectName(QString::fromUtf8("configtype2system"));
        configtype2system->resize(850, 498);
        gridLayout_3 = new QGridLayout(configtype2system);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        frame_14 = new QFrame(configtype2system);
        frame_14->setObjectName(QString::fromUtf8("frame_14"));
        frame_14->setFrameShape(QFrame::StyledPanel);
        frame_14->setFrameShadow(QFrame::Raised);
        gridLayout_13 = new QGridLayout(frame_14);
        gridLayout_13->setObjectName(QString::fromUtf8("gridLayout_13"));
        comboBox_feedwaterpressuresensorid_2 = new QComboBox(frame_14);
        comboBox_feedwaterpressuresensorid_2->setObjectName(QString::fromUtf8("comboBox_feedwaterpressuresensorid_2"));
        comboBox_feedwaterpressuresensorid_2->setMinimumSize(QSize(200, 40));

        gridLayout_13->addWidget(comboBox_feedwaterpressuresensorid_2, 1, 1, 1, 1);

        label_43 = new QLabel(frame_14);
        label_43->setObjectName(QString::fromUtf8("label_43"));

        gridLayout_13->addWidget(label_43, 0, 0, 1, 2);

        label_51 = new QLabel(frame_14);
        label_51->setObjectName(QString::fromUtf8("label_51"));

        gridLayout_13->addWidget(label_51, 1, 0, 1, 1);


        gridLayout_3->addWidget(frame_14, 1, 0, 1, 1);

        frame = new QFrame(configtype2system);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        horizontalLayout_4 = new QHBoxLayout(frame);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        checkBox_type2_system_control_2 = new QCheckBox(frame);
        checkBox_type2_system_control_2->setObjectName(QString::fromUtf8("checkBox_type2_system_control_2"));

        horizontalLayout_4->addWidget(checkBox_type2_system_control_2);

        pushButton_set_t2_system_2 = new QPushButton(frame);
        pushButton_set_t2_system_2->setObjectName(QString::fromUtf8("pushButton_set_t2_system_2"));

        horizontalLayout_4->addWidget(pushButton_set_t2_system_2);


        gridLayout_3->addWidget(frame, 0, 0, 1, 1);

        frame_17 = new QFrame(configtype2system);
        frame_17->setObjectName(QString::fromUtf8("frame_17"));
        frame_17->setFrameShape(QFrame::StyledPanel);
        frame_17->setFrameShadow(QFrame::Raised);
        gridLayout_2 = new QGridLayout(frame_17);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        label_54 = new QLabel(frame_17);
        label_54->setObjectName(QString::fromUtf8("label_54"));

        gridLayout_2->addWidget(label_54, 0, 0, 1, 1);

        label_55 = new QLabel(frame_17);
        label_55->setObjectName(QString::fromUtf8("label_55"));

        gridLayout_2->addWidget(label_55, 1, 0, 1, 1);

        label_56 = new QLabel(frame_17);
        label_56->setObjectName(QString::fromUtf8("label_56"));

        gridLayout_2->addWidget(label_56, 2, 0, 1, 1);

        spinBox_minPressure = new QSpinBox(frame_17);
        spinBox_minPressure->setObjectName(QString::fromUtf8("spinBox_minPressure"));
        spinBox_minPressure->setMaximum(20);

        gridLayout_2->addWidget(spinBox_minPressure, 2, 1, 1, 1);

        label_57 = new QLabel(frame_17);
        label_57->setObjectName(QString::fromUtf8("label_57"));

        gridLayout_2->addWidget(label_57, 3, 0, 1, 1);

        spinBox_maxPressure = new QSpinBox(frame_17);
        spinBox_maxPressure->setObjectName(QString::fromUtf8("spinBox_maxPressure"));
        spinBox_maxPressure->setMaximum(20);

        gridLayout_2->addWidget(spinBox_maxPressure, 3, 1, 1, 1);

        label_58 = new QLabel(frame_17);
        label_58->setObjectName(QString::fromUtf8("label_58"));

        gridLayout_2->addWidget(label_58, 4, 0, 1, 1);

        spinBox_safeSystemOffPressure = new QSpinBox(frame_17);
        spinBox_safeSystemOffPressure->setObjectName(QString::fromUtf8("spinBox_safeSystemOffPressure"));
        spinBox_safeSystemOffPressure->setMaximum(20);

        gridLayout_2->addWidget(spinBox_safeSystemOffPressure, 4, 1, 1, 1);

        comboBox_pressuresensor = new QComboBox(frame_17);
        comboBox_pressuresensor->setObjectName(QString::fromUtf8("comboBox_pressuresensor"));
        comboBox_pressuresensor->setMinimumSize(QSize(200, 40));

        gridLayout_2->addWidget(comboBox_pressuresensor, 1, 1, 1, 1);


        gridLayout_3->addWidget(frame_17, 3, 1, 1, 2);

        frame_15 = new QFrame(configtype2system);
        frame_15->setObjectName(QString::fromUtf8("frame_15"));
        frame_15->setFrameShape(QFrame::StyledPanel);
        frame_15->setFrameShadow(QFrame::Raised);
        gridLayout = new QGridLayout(frame_15);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        spinBox_rinsingOnTime_2 = new QSpinBox(frame_15);
        spinBox_rinsingOnTime_2->setObjectName(QString::fromUtf8("spinBox_rinsingOnTime_2"));
        spinBox_rinsingOnTime_2->setMaximum(99999);

        gridLayout->addWidget(spinBox_rinsingOnTime_2, 1, 1, 1, 1);

        label_45 = new QLabel(frame_15);
        label_45->setObjectName(QString::fromUtf8("label_45"));

        gridLayout->addWidget(label_45, 1, 0, 1, 1);

        label_48 = new QLabel(frame_15);
        label_48->setObjectName(QString::fromUtf8("label_48"));

        gridLayout->addWidget(label_48, 4, 0, 1, 1);

        spinBox_DiversionOffTime_2 = new QSpinBox(frame_15);
        spinBox_DiversionOffTime_2->setObjectName(QString::fromUtf8("spinBox_DiversionOffTime_2"));
        spinBox_DiversionOffTime_2->setMaximum(99999);

        gridLayout->addWidget(spinBox_DiversionOffTime_2, 3, 1, 1, 1);

        label_44 = new QLabel(frame_15);
        label_44->setObjectName(QString::fromUtf8("label_44"));

        gridLayout->addWidget(label_44, 0, 0, 1, 1);

        label_47 = new QLabel(frame_15);
        label_47->setObjectName(QString::fromUtf8("label_47"));

        gridLayout->addWidget(label_47, 3, 0, 1, 1);

        label_46 = new QLabel(frame_15);
        label_46->setObjectName(QString::fromUtf8("label_46"));

        gridLayout->addWidget(label_46, 2, 0, 1, 1);

        spinBox_recerculationOnTime = new QSpinBox(frame_15);
        spinBox_recerculationOnTime->setObjectName(QString::fromUtf8("spinBox_recerculationOnTime"));
        spinBox_recerculationOnTime->setMaximum(99999);

        gridLayout->addWidget(spinBox_recerculationOnTime, 5, 1, 1, 1);

        spinBox_recerculationOffTime = new QSpinBox(frame_15);
        spinBox_recerculationOffTime->setObjectName(QString::fromUtf8("spinBox_recerculationOffTime"));
        spinBox_recerculationOffTime->setMaximum(99999);

        gridLayout->addWidget(spinBox_recerculationOffTime, 6, 1, 1, 1);

        spinBox_diversionOnTime_2 = new QSpinBox(frame_15);
        spinBox_diversionOnTime_2->setObjectName(QString::fromUtf8("spinBox_diversionOnTime_2"));
        spinBox_diversionOnTime_2->setMaximum(99999);

        gridLayout->addWidget(spinBox_diversionOnTime_2, 2, 1, 1, 1);

        label_49 = new QLabel(frame_15);
        label_49->setObjectName(QString::fromUtf8("label_49"));

        gridLayout->addWidget(label_49, 5, 0, 1, 1);

        spinBox_pressureBulidTime_2 = new QSpinBox(frame_15);
        spinBox_pressureBulidTime_2->setObjectName(QString::fromUtf8("spinBox_pressureBulidTime_2"));
        spinBox_pressureBulidTime_2->setMaximum(99999);

        gridLayout->addWidget(spinBox_pressureBulidTime_2, 4, 1, 1, 1);

        label_50 = new QLabel(frame_15);
        label_50->setObjectName(QString::fromUtf8("label_50"));

        gridLayout->addWidget(label_50, 6, 0, 1, 1);


        gridLayout_3->addWidget(frame_15, 2, 0, 2, 1);

        frame_16 = new QFrame(configtype2system);
        frame_16->setObjectName(QString::fromUtf8("frame_16"));
        frame_16->setFrameShape(QFrame::StyledPanel);
        frame_16->setFrameShadow(QFrame::Raised);
        gridLayout_4 = new QGridLayout(frame_16);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        spinBox_overFlowPulses = new QSpinBox(frame_16);
        spinBox_overFlowPulses->setObjectName(QString::fromUtf8("spinBox_overFlowPulses"));
        spinBox_overFlowPulses->setMaximum(2000);

        gridLayout_4->addWidget(spinBox_overFlowPulses, 3, 1, 1, 1);

        label_60 = new QLabel(frame_16);
        label_60->setObjectName(QString::fromUtf8("label_60"));

        gridLayout_4->addWidget(label_60, 3, 0, 1, 1);

        label_59 = new QLabel(frame_16);
        label_59->setObjectName(QString::fromUtf8("label_59"));

        gridLayout_4->addWidget(label_59, 2, 0, 1, 1);

        label_53 = new QLabel(frame_16);
        label_53->setObjectName(QString::fromUtf8("label_53"));

        gridLayout_4->addWidget(label_53, 1, 0, 1, 1);

        comboBox_flowmeter = new QComboBox(frame_16);
        comboBox_flowmeter->setObjectName(QString::fromUtf8("comboBox_flowmeter"));
        comboBox_flowmeter->setMinimumSize(QSize(200, 40));

        gridLayout_4->addWidget(comboBox_flowmeter, 1, 1, 1, 1);

        spinBox_underFlowPulses = new QSpinBox(frame_16);
        spinBox_underFlowPulses->setObjectName(QString::fromUtf8("spinBox_underFlowPulses"));
        spinBox_underFlowPulses->setMaximum(2000);

        gridLayout_4->addWidget(spinBox_underFlowPulses, 2, 1, 1, 1);

        label_52 = new QLabel(frame_16);
        label_52->setObjectName(QString::fromUtf8("label_52"));

        gridLayout_4->addWidget(label_52, 0, 0, 1, 1);


        gridLayout_3->addWidget(frame_16, 0, 1, 3, 2);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        pushButton_initializetype2syatem_2 = new QPushButton(configtype2system);
        pushButton_initializetype2syatem_2->setObjectName(QString::fromUtf8("pushButton_initializetype2syatem_2"));

        horizontalLayout_5->addWidget(pushButton_initializetype2syatem_2);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_2);


        gridLayout_3->addLayout(horizontalLayout_5, 4, 0, 1, 3);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);

        pushButtonclose = new QPushButton(configtype2system);
        pushButtonclose->setObjectName(QString::fromUtf8("pushButtonclose"));

        horizontalLayout->addWidget(pushButtonclose);


        gridLayout_3->addLayout(horizontalLayout, 5, 0, 1, 3);


        retranslateUi(configtype2system);

        QMetaObject::connectSlotsByName(configtype2system);
    } // setupUi

    void retranslateUi(QDialog *configtype2system)
    {
        configtype2system->setWindowTitle(QCoreApplication::translate("configtype2system", "Dialog", nullptr));
        label_43->setText(QCoreApplication::translate("configtype2system", "configure Inputs:", nullptr));
        label_51->setText(QCoreApplication::translate("configtype2system", "feed water Pressure Sensor ID", nullptr));
        checkBox_type2_system_control_2->setText(QCoreApplication::translate("configtype2system", "Type 2 System Control", nullptr));
        pushButton_set_t2_system_2->setText(QCoreApplication::translate("configtype2system", "set", nullptr));
        label_54->setText(QCoreApplication::translate("configtype2system", "configure Pressure sensor:", nullptr));
        label_55->setText(QCoreApplication::translate("configtype2system", "Pressure Sensor:", nullptr));
        label_56->setText(QCoreApplication::translate("configtype2system", "Minimum Pressue:", nullptr));
        label_57->setText(QCoreApplication::translate("configtype2system", "Maximum Pressure:", nullptr));
        label_58->setText(QCoreApplication::translate("configtype2system", "Safe System Off Pressure:", nullptr));
        label_45->setText(QCoreApplication::translate("configtype2system", "Rinsing Valve On Time:", nullptr));
        label_48->setText(QCoreApplication::translate("configtype2system", "Pressure Build Time:", nullptr));
        label_44->setText(QCoreApplication::translate("configtype2system", "Configure Timings:( in Seconds)", nullptr));
        label_47->setText(QCoreApplication::translate("configtype2system", "Diversion Valve Off Time:", nullptr));
        label_46->setText(QCoreApplication::translate("configtype2system", "Diversion Valve On Time:", nullptr));
        label_49->setText(QCoreApplication::translate("configtype2system", "Recirculation On Time:", nullptr));
        label_50->setText(QCoreApplication::translate("configtype2system", "Recirculation Off Time:", nullptr));
        label_60->setText(QCoreApplication::translate("configtype2system", "OverFlow Pulses:", nullptr));
        label_59->setText(QCoreApplication::translate("configtype2system", "UnderFlow Pulses:", nullptr));
        label_53->setText(QCoreApplication::translate("configtype2system", "Flowmeter", nullptr));
        label_52->setText(QCoreApplication::translate("configtype2system", "configure Flowmeter:", nullptr));
        pushButton_initializetype2syatem_2->setText(QCoreApplication::translate("configtype2system", "save", nullptr));
        pushButtonclose->setText(QCoreApplication::translate("configtype2system", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configtype2system: public Ui_configtype2system {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGTYPE2SYSTEM_H
