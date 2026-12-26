# QT -= gui
QT += widgets
QT += serialport

win32:DESTDIR = "C:/PureWaterSystem/lib"
unix:DESTDIR = "/opt/wapp/lib"

TEMPLATE = lib
DEFINES += SHAIRED_LIBRARY

TARGET  = IOCom
VERSION  = 1.0.0.0
CONFIG += skip_target_version_ext
DEFINES += APP_NAME=$$TARGET
DEFINES += APP_VERSION=$$VERSION

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    leakdetector.cpp \
    level_control.cpp \
    sdio/cserialio.cpp \
    sdio/iocom.cpp \
    sdio/iosyscontrol.cpp \
    sdio/sdio.cpp \
    sysinfo.cpp \
    type1control.cpp \
    type2control.cpp

HEADERS += \
    ../include/SDIO/iocom.h \
    ../include/customEvents/custom_gui_events.h \
    leakdetector.h \
    level_control.h \
    sdio/commands.h \
    sdio/cserialio.h \
    ../include/SDIO/io_settings.h \
    sdio/sdio.h \
    sysinfo.h \
    type1control.h \
    type2control.h

# Default rules for deployment.
# unix {
#     target.path = /usr/lib
# }
# !isEmpty(target.path): INSTALLS += target

# INCLUDEPATH += "C:\local\boost_1_80_0"

#debug-------
# CONFIG(debug, debug|release) {

#win32:LIBS += -L"C:\opencv_343\opencv\build\x64\vc14\lib" \
#              -lopencv_world343d

# LIBS += -L"C:\local\boost_1_80_0\lib64-msvc-14.2" \
        # -llibboost_thread-vc142-mt-gd-x64-1_80
#              -lboost_serialization-vc140-mt-gd-1_62 \
#              -lboost_chrono-vc140-mt-gd-1_62

#win32:LIBS += -L"C:/cryptopp/x64/Output/Debug"
#win32:LIBS += -lcryptlib
# }

#release-------
# CONFIG(release, debug|release) {

#LIBS += -L"C:\opencv_343\opencv\build\x64\vc14\lib" \
#              -lopencv_world343

#LIBS += -L"C:/boost/lib" \
#              -lboost_serialization-vc140-mt-1_62 \
#              -lboost_chrono-vc140-mt-1_62

#LIBS += -L"C:/cryptopp/x64/Output/Release"
#LIBS += -lcryptlib
# }

INCLUDEPATH += "../include"

win32:LIBS += -L"C:/PureWaterSystem/lib" \
        -lsettingsAdapter

unix:LIBS += -L"/opt/wapp/lib" \
        -lSettingsAdapter

DISTFILES += \
    to_do.tasks
