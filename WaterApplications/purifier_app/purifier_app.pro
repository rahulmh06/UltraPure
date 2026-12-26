QT += quick serialport

win32:DESTDIR = "C:\PureWaterSystem"
unix:DESTDIR = "/opt/wapp"

TEMPLATE = app
TARGET = purifier_app

SOURCES += \
    alarm.cpp \
    conductivity.cpp \
    csession.cpp \
    level.cpp \
    main.cpp \
    mname.cpp \
    qtquick2applicationviewer/qtquick2applicationviewer.cpp \
    type2control.cpp

DISTFILES += \
    qtquick2applicationviewer/qtquick2applicationviewer.pri

HEADERS += \
    alarm.h \
    conductivity.h \
    csession.h \
    level.h \
    mname.h \
    qtquick2applicationviewer/qtquick2applicationviewer.h \
    type2control.h

RESOURCES += \
    ../purifier_ui/qml.qrc

#win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../../../purifier/ -ldate_time
#else:win32:CONFIG(debug, debug|release):

win32:LIBS += -L"C:/PureWaterSystem/lib" \
        -lSettingsAdapter \
        -lIOCom

unix:LIBS += -L"/opt/wapp/lib" \
        -lSettingsAdapter \
        -lIOCom



## Add more folders to ship with the application, here
#folder_01.source = qml/QtQuickSampleApp
#folder_01.target = qml
#DEPLOYMENTFOLDERS = folder_01

## Additional import path used to resolve QML modules in Creator's code model
#QML_IMPORT_PATH =

## The .cpp file which was generated for your project. Feel free to hack it.
#SOURCES += main.cpp

## Installation path
## target.path =

## Please do not modify the following two lines. Required for deployment.
#include(qtquick2applicationviewer/qtquick2applicationviewer.pri)
#qtcAddDeployment()

## Adds the QtQuickSampleLib project path to the header file include lookup path
#INCLUDEPATH += $$PWD/../QtQuickSampleLib

## Adds the QtQuickSampleLib.lib to the linker
#win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../QtQuickSampleLib/release/ -lQtQuickSampleLib
#else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../QtQuickSampleLib/debug/ -lQtQuickSampleLib
