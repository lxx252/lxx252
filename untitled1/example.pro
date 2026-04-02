QT += core gui widgets sql charts printsupport
CONFIG += c++17

TARGET = radar
TEMPLATE = app

SOURCES += \
    aspectratiolabel.cpp \
    aspectrationlabel.cpp \
    main.cpp \
    radar.cpp \

HEADERS += \
    aspectratiolabel.h \
    aspectrationlabel.h \
    radar.h \
    radar.h

RESOURCES += res.qrc




