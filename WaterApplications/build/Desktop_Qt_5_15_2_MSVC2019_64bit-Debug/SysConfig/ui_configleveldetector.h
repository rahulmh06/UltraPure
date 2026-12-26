/********************************************************************************
** Form generated from reading UI file 'configleveldetector.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONFIGLEVELDETECTOR_H
#define UI_CONFIGLEVELDETECTOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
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

class Ui_configleveldetector
{
public:
    QGridLayout *gridLayout;
    QCheckBox *checkBox_enable_levelmes;
    QFrame *line_2;
    QFrame *line;
    QVBoxLayout *verticalLayout;
    QLabel *label_13;
    QHBoxLayout *horizontalLayout;
    QLabel *label_14;
    QSpinBox *spinBox_empty;
    QPushButton *pushButton_empty;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_15;
    QSpinBox *spinBox_full;
    QPushButton *pushButton_full;
    QPushButton *pushButton_minmaxstart;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_16;
    QSpinBox *spinBox_min;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_17;
    QSpinBox *spinBox_max;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_18;
    QSpinBox *spinBox_start;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_19;
    QSpinBox *spinBox_liters;
    QPushButton *pushButtonclose;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_enablelevel;

    void setupUi(QDialog *configleveldetector)
    {
        if (configleveldetector->objectName().isEmpty())
            configleveldetector->setObjectName(QString::fromUtf8("configleveldetector"));
        configleveldetector->resize(428, 387);
        gridLayout = new QGridLayout(configleveldetector);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        checkBox_enable_levelmes = new QCheckBox(configleveldetector);
        checkBox_enable_levelmes->setObjectName(QString::fromUtf8("checkBox_enable_levelmes"));

        gridLayout->addWidget(checkBox_enable_levelmes, 0, 0, 1, 1);

        line_2 = new QFrame(configleveldetector);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);

        gridLayout->addWidget(line_2, 3, 0, 1, 4);

        line = new QFrame(configleveldetector);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        gridLayout->addWidget(line, 1, 0, 1, 4);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label_13 = new QLabel(configleveldetector);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        verticalLayout->addWidget(label_13);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label_14 = new QLabel(configleveldetector);
        label_14->setObjectName(QString::fromUtf8("label_14"));

        horizontalLayout->addWidget(label_14);

        spinBox_empty = new QSpinBox(configleveldetector);
        spinBox_empty->setObjectName(QString::fromUtf8("spinBox_empty"));
        spinBox_empty->setMinimumSize(QSize(150, 0));
        spinBox_empty->setMaximum(10000);

        horizontalLayout->addWidget(spinBox_empty);

        pushButton_empty = new QPushButton(configleveldetector);
        pushButton_empty->setObjectName(QString::fromUtf8("pushButton_empty"));
        pushButton_empty->setMinimumSize(QSize(0, 40));

        horizontalLayout->addWidget(pushButton_empty);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_15 = new QLabel(configleveldetector);
        label_15->setObjectName(QString::fromUtf8("label_15"));

        horizontalLayout_2->addWidget(label_15);

        spinBox_full = new QSpinBox(configleveldetector);
        spinBox_full->setObjectName(QString::fromUtf8("spinBox_full"));
        spinBox_full->setMinimumSize(QSize(150, 0));
        spinBox_full->setMaximum(20000);

        horizontalLayout_2->addWidget(spinBox_full);

        pushButton_full = new QPushButton(configleveldetector);
        pushButton_full->setObjectName(QString::fromUtf8("pushButton_full"));
        pushButton_full->setMinimumSize(QSize(0, 40));

        horizontalLayout_2->addWidget(pushButton_full);


        verticalLayout->addLayout(horizontalLayout_2);


        gridLayout->addLayout(verticalLayout, 2, 0, 1, 4);

        pushButton_minmaxstart = new QPushButton(configleveldetector);
        pushButton_minmaxstart->setObjectName(QString::fromUtf8("pushButton_minmaxstart"));
        pushButton_minmaxstart->setMinimumSize(QSize(0, 40));

        gridLayout->addWidget(pushButton_minmaxstart, 4, 3, 1, 1);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_16 = new QLabel(configleveldetector);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        horizontalLayout_3->addWidget(label_16);

        spinBox_min = new QSpinBox(configleveldetector);
        spinBox_min->setObjectName(QString::fromUtf8("spinBox_min"));
        spinBox_min->setMinimumSize(QSize(150, 0));
        spinBox_min->setMaximum(100);

        horizontalLayout_3->addWidget(spinBox_min);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_17 = new QLabel(configleveldetector);
        label_17->setObjectName(QString::fromUtf8("label_17"));

        horizontalLayout_4->addWidget(label_17);

        spinBox_max = new QSpinBox(configleveldetector);
        spinBox_max->setObjectName(QString::fromUtf8("spinBox_max"));
        spinBox_max->setMinimumSize(QSize(150, 0));
        spinBox_max->setMaximum(100);

        horizontalLayout_4->addWidget(spinBox_max);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_18 = new QLabel(configleveldetector);
        label_18->setObjectName(QString::fromUtf8("label_18"));

        horizontalLayout_5->addWidget(label_18);

        spinBox_start = new QSpinBox(configleveldetector);
        spinBox_start->setObjectName(QString::fromUtf8("spinBox_start"));
        spinBox_start->setMinimumSize(QSize(150, 0));
        spinBox_start->setMaximum(100);

        horizontalLayout_5->addWidget(spinBox_start);


        verticalLayout_2->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_19 = new QLabel(configleveldetector);
        label_19->setObjectName(QString::fromUtf8("label_19"));

        horizontalLayout_6->addWidget(label_19);

        spinBox_liters = new QSpinBox(configleveldetector);
        spinBox_liters->setObjectName(QString::fromUtf8("spinBox_liters"));
        spinBox_liters->setMinimumSize(QSize(150, 0));
        spinBox_liters->setMaximum(100);

        horizontalLayout_6->addWidget(spinBox_liters);


        verticalLayout_2->addLayout(horizontalLayout_6);


        gridLayout->addLayout(verticalLayout_2, 4, 0, 1, 3);

        pushButtonclose = new QPushButton(configleveldetector);
        pushButtonclose->setObjectName(QString::fromUtf8("pushButtonclose"));

        gridLayout->addWidget(pushButtonclose, 5, 3, 1, 1);

        horizontalSpacer = new QSpacerItem(303, 26, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 5, 0, 1, 3);

        pushButton_enablelevel = new QPushButton(configleveldetector);
        pushButton_enablelevel->setObjectName(QString::fromUtf8("pushButton_enablelevel"));
        pushButton_enablelevel->setMinimumSize(QSize(0, 40));

        gridLayout->addWidget(pushButton_enablelevel, 0, 3, 1, 1);


        retranslateUi(configleveldetector);

        QMetaObject::connectSlotsByName(configleveldetector);
    } // setupUi

    void retranslateUi(QDialog *configleveldetector)
    {
        configleveldetector->setWindowTitle(QCoreApplication::translate("configleveldetector", "Dialog", nullptr));
        checkBox_enable_levelmes->setText(QCoreApplication::translate("configleveldetector", "level measure Enable", nullptr));
        label_13->setText(QCoreApplication::translate("configleveldetector", "Calibrate Level", nullptr));
        label_14->setText(QCoreApplication::translate("configleveldetector", "Empty(count):", nullptr));
        pushButton_empty->setText(QCoreApplication::translate("configleveldetector", "Set", nullptr));
        label_15->setText(QCoreApplication::translate("configleveldetector", "Full(count):", nullptr));
        pushButton_full->setText(QCoreApplication::translate("configleveldetector", "Set", nullptr));
        pushButton_minmaxstart->setText(QCoreApplication::translate("configleveldetector", "Set", nullptr));
        label_16->setText(QCoreApplication::translate("configleveldetector", "Min%:", nullptr));
        label_17->setText(QCoreApplication::translate("configleveldetector", "Max%:", nullptr));
        label_18->setText(QCoreApplication::translate("configleveldetector", "Start%:", nullptr));
        label_19->setText(QCoreApplication::translate("configleveldetector", "Liters%:", nullptr));
        pushButtonclose->setText(QCoreApplication::translate("configleveldetector", "Close", nullptr));
        pushButton_enablelevel->setText(QCoreApplication::translate("configleveldetector", "Set", nullptr));
    } // retranslateUi

};

namespace Ui {
    class configleveldetector: public Ui_configleveldetector {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONFIGLEVELDETECTOR_H
