QT -= gui

# DESTDIR = "$$PWD/../lib"
win32:DESTDIR = "C:/PureWaterSystem/lib"
unix:DESTDIR = "/opt/wapp/lib"

TEMPLATE = lib
# CONFIG += staticlib
DEFINES += SHAIRED_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    encode_decode/Base64.cpp \
    ss_src/bulk_setting.cpp \
    ss_src/configuration.cpp \
    ss_src/defaults_holder.cpp \
    ss_src/enum.cpp \
    ss_src/error.cpp \
    ss_src/file_storage.cpp \
    ss_src/settingsadapter.cpp \
    ss_src/util.cpp

HEADERS += \
    ../include/settingsadapter.h \
    ss/array.h \
    ss/bulk_setting.h \
    ss/configuration.h \
    ss/const_.h \
    ss/defaults_holder.h \
    ss/enum.h \
    ss/error.h \
    ss/file_storage.h \
    ss/fwd.h \
    ss/setting.h \
    ss/setting_storage.h \
    ss/template.h \
    ss/ts.h \
    ss/util.h

# Default rules for deployment.
# unix {
#     target.path = $$[QT_INSTALL_PLUGINS]/generic
# }
# !isEmpty(target.path): INSTALLS += target
