QT       += core gui serialport

win32:DESTDIR = "C:\PureWaterSystem"
unix:DESTDIR = "/opt/wapp"

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET  = SysConfig
VERSION  = 1.0.0.0
CONFIG += skip_target_version_ext
DEFINES += APP_NAME=$$TARGET
DEFINES += APP_VERSION=$$VERSION

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    configconductivity.cpp \
    configdigitaloutput.cpp \
    configleakdetector.cpp \
    configleveldetector.cpp \
    configtype2system.cpp \
    logconfig.cpp \
    main.cpp \
    dashboard.cpp \
    systeminfo.cpp

HEADERS += \
    ../include/level_config.h \
    ../include/settingsadapter.h \
    ../include/t1_config.h \
    ../include/t2_config.h \
    configconductivity.h \
    configdigitaloutput.h \
    configleakdetector.h \
    configleveldetector.h \
    configtype2system.h \
    dashboard.h \
    logconfig.h \
    systeminfo.h

FORMS += \
    configconductivity.ui \
    configdigitaloutput.ui \
    configleakdetector.ui \
    configleveldetector.ui \
    configtype2system.ui \
    dashboard.ui \
    logconfig.ui \
    systeminfo.ui

# Default rules for deployment.
# qnx: target.path = /tmp/$${TARGET}/bin
# else: unix:!android: target.path = /opt/$${TARGET}/bin
# !isEmpty(target.path): INSTALLS += target

INCLUDEPATH += "../include"

win32:LIBS += -L"C:/PureWaterSystem/lib" \
        -lSettingsAdapter \
        -lIOCom

unix:LIBS += -L"/opt/wapp/lib" \
        -lSettingsAdapter \
        -lIOCom
