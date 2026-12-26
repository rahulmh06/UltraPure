/********************************************************************************
** Form generated from reading UI file 'configconductivity.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGCONDUCTIVITY_H
#define UI_CONFIGCONDUCTIVITY_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_configConductivity
{
public:
    QGridLayout *gridLayout;
    QFrame *frame_type2;
    QVBoxLayout *verticalLayout_5;
    QLabel *label;
    QHBoxLayout *horizontalLayout;
    QLabel *label_4;
    QComboBox *comboBox_feedwatecellId;
    QDoubleSpinBox *spinBox_feedwatecellId;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_5;
    QComboBox *comboBox_revOsmcellid;
    QDoubleSpinBox *spinBox_revOsmcellid;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_6;
    QComboBox *comboBox_type2cellid;
    QDoubleSpinBox *spinBox_type2cellid;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_7;
    QComboBox *comboBox_tankcellid;
    QDoubleSpinBox *spinBox_tankcellid;
    QFrame *frame_type1;
    QVBoxLayout *verticalLayout;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_11;
    QComboBox *comboBox_t1_pointofusecellid;
    QDoubleSpinBox *spinBox_pointofusecellid;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_15;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_setCell;
    QPushButton *pushButtonclose;

    void setupUi(QDialog *configConductivity)
    {
        if (configConductivity->objectName().isEmpty())
            configConductivity->setObjectName(QString::fromUtf8("configConductivity"));
        configConductivity->resize(910, 367);
        gridLayout = new QGridLayout(configConductivity);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        frame_type2 = new QFrame(configConductivity);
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

        comboBox_feedwatecellId = new QComboBox(frame_type2);
        comboBox_feedwatecellId->setObjectName(QString::fromUtf8("comboBox_feedwatecellId"));
        comboBox_feedwatecellId->setMinimumSize(QSize(200, 40));

        horizontalLayout->addWidget(comboBox_feedwatecellId);

        spinBox_feedwatecellId = new QDoubleSpinBox(frame_type2);
        spinBox_feedwatecellId->setObjectName(QString::fromUtf8("spinBox_feedwatecellId"));
        spinBox_feedwatecellId->setMinimumSize(QSize(0, 40));
        spinBox_feedwatecellId->setDecimals(4);
        spinBox_feedwatecellId->setMinimum(0.000100000000000);
        spinBox_feedwatecellId->setMaximum(1.000000000000000);
        spinBox_feedwatecellId->setSingleStep(0.001000000000000);

        horizontalLayout->addWidget(spinBox_feedwatecellId);


        verticalLayout_5->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_5 = new QLabel(frame_type2);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_2->addWidget(label_5);

        comboBox_revOsmcellid = new QComboBox(frame_type2);
        comboBox_revOsmcellid->setObjectName(QString::fromUtf8("comboBox_revOsmcellid"));
        comboBox_revOsmcellid->setMinimumSize(QSize(200, 40));

        horizontalLayout_2->addWidget(comboBox_revOsmcellid);

        spinBox_revOsmcellid = new QDoubleSpinBox(frame_type2);
        spinBox_revOsmcellid->setObjectName(QString::fromUtf8("spinBox_revOsmcellid"));
        spinBox_revOsmcellid->setMinimumSize(QSize(0, 40));
        spinBox_revOsmcellid->setDecimals(4);
        spinBox_revOsmcellid->setMinimum(0.000100000000000);
        spinBox_revOsmcellid->setMaximum(1.000000000000000);
        spinBox_revOsmcellid->setSingleStep(0.001000000000000);

        horizontalLayout_2->addWidget(spinBox_revOsmcellid);


        verticalLayout_5->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_6 = new QLabel(frame_type2);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_3->addWidget(label_6);

        comboBox_type2cellid = new QComboBox(frame_type2);
        comboBox_type2cellid->setObjectName(QString::fromUtf8("comboBox_type2cellid"));
        comboBox_type2cellid->setMinimumSize(QSize(200, 40));

        horizontalLayout_3->addWidget(comboBox_type2cellid);

        spinBox_type2cellid = new QDoubleSpinBox(frame_type2);
        spinBox_type2cellid->setObjectName(QString::fromUtf8("spinBox_type2cellid"));
        spinBox_type2cellid->setMinimumSize(QSize(0, 40));
        spinBox_type2cellid->setDecimals(4);
        spinBox_type2cellid->setMinimum(0.000100000000000);
        spinBox_type2cellid->setMaximum(1.000000000000000);
        spinBox_type2cellid->setSingleStep(0.001000000000000);

        horizontalLayout_3->addWidget(spinBox_type2cellid);


        verticalLayout_5->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_7 = new QLabel(frame_type2);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_4->addWidget(label_7);

        comboBox_tankcellid = new QComboBox(frame_type2);
        comboBox_tankcellid->setObjectName(QString::fromUtf8("comboBox_tankcellid"));
        comboBox_tankcellid->setMinimumSize(QSize(200, 40));

        horizontalLayout_4->addWidget(comboBox_tankcellid);

        spinBox_tankcellid = new QDoubleSpinBox(frame_type2);
        spinBox_tankcellid->setObjectName(QString::fromUtf8("spinBox_tankcellid"));
        spinBox_tankcellid->setMinimumSize(QSize(0, 40));
        spinBox_tankcellid->setDecimals(4);
        spinBox_tankcellid->setMinimum(0.000100000000000);
        spinBox_tankcellid->setMaximum(1.000000000000000);
        spinBox_tankcellid->setSingleStep(0.001000000000000);

        horizontalLayout_4->addWidget(spinBox_tankcellid);


        verticalLayout_5->addLayout(horizontalLayout_4);


        gridLayout->addWidget(frame_type2, 0, 0, 1, 1);

        frame_type1 = new QFrame(configConductivity);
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

        comboBox_t1_pointofusecellid = new QComboBox(frame_type1);
        comboBox_t1_pointofusecellid->setObjectName(QString::fromUtf8("comboBox_t1_pointofusecellid"));
        comboBox_t1_pointofusecellid->setMinimumSize(QSize(200, 40));

        horizontalLayout_8->addWidget(comboBox_t1_pointofusecellid);

        spinBox_pointofusecellid = new QDoubleSpinBox(frame_type1);
        spinBox_pointofusecellid->setObjectName(QString::fromUtf8("spinBox_pointofusecellid"));
        spinBox_pointofusecellid->setMinimumSize(QSize(0, 40));
        spinBox_pointofusecellid->setDecimals(4);
        spinBox_pointofusecellid->setMinimum(0.000100000000000);
        spinBox_pointofusecellid->setMaximum(1.000000000000000);
        spinBox_pointofusecellid->setSingleStep(0.001000000000000);

        horizontalLayout_8->addWidget(spinBox_pointofusecellid);


        verticalLayout->addLayout(horizontalLayout_8);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        gridLayout->addWidget(frame_type1, 0, 1, 1, 1);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_15->addItem(horizontalSpacer);

        pushButton_setCell = new QPushButton(configConductivity);
        pushButton_setCell->setObjectName(QString::fromUtf8("pushButton_setCell"));
        pushButton_setCell->setMinimumSize(QSize(0, 40));

        horizontalLayout_15->addWidget(pushButton_setCell);

        pushButtonclose = new QPushButton(configConductivity);
        pushButtonclose->setObjectName(QString::fromUtf8("pushButtonclose"));

        horizontalLayout_15->addWidget(pushButtonclose);


        gridLayout->addLayout(horizontalLayout_15, 1, 0, 1, 2);


        retranslateUi(configConductivity);

        QMetaObject::connectSlotsByName(configConductivity);
    } // setupUi

    void retranslateUi(QDialog *configConductivity)
    {
        configConductivity->setWindowTitle(QCoreApplication::translate("configConductivity", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("configConductivity", "Type 2 :", nullptr));
        label_4->setText(QCoreApplication::translate("configConductivity", "T2-FeedWater", nullptr));
        label_5->setText(QCoreApplication::translate("configConductivity", "T2-Reverse Osmosis", nullptr));
        label_6->setText(QCoreApplication::translate("configConductivity", "T2-Type_II", nullptr));
        label_7->setText(QCoreApplication::translate("configConductivity", "T2-Tank", nullptr));
        label_3->setText(QCoreApplication::translate("configConductivity", "Type 1 :", nullptr));
        label_11->setText(QCoreApplication::translate("configConductivity", "T1-Point of Use", nullptr));
        pushButton_setCell->setText(QCoreApplication::translate("configConductivity", "Set", nullptr));
        pushButtonclose->setText(QCoreApplication::translate("configConductivity", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configConductivity: public Ui_configConductivity {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGCONDUCTIVITY_H
