QT += widgets
CONFIG += c++17
DEFINES += _USE_MATH_DEFINES
QT += core gui xml svg
INCLUDEPATH += "C:/QGIS/msys64_QtQGisAll/worldTiff"
LIBS += -L"C:/QGIS/msys64_QtQGisAll/mingw64/lib" -lqgis_core -lqgis_gui

SOURCES += \
    Digitizetool.cpp \
    Geojump.cpp \
    layermanager.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Digitizetool.h \
    Geojump.h \
    layermanager.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

RESOURCES += \
    Resources.qrc

