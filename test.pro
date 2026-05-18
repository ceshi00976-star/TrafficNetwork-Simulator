QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    myedge.cpp \
    mypoint.cpp \
    mywidget.cpp \
    trafficengine.cpp

HEADERS += \
    myedge.h \
    mypoint.h \
    mywidget.h \
    trafficengine.h

FORMS += \
    mywidget.ui

#TRANSLATIONS += \
   # test_zh_CN.ts
#CONFIG += lrelease
#CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Resource.qrc

DISTFILES += \
    Button.qss
QMAKE_CXXFLAGS += -Wno-error=implicit-function-declaration