QT += core gui widgets
CONFIG += c++17

TARGET = Lab4_VectorEditor
TEMPLATE = app

# Чтобы русские строки в исходниках корректно собирались в Visual Studio (MSVC)
msvc: QMAKE_CXXFLAGS += /utf-8

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    canvas.cpp \
    scene.cpp \
    shape.cpp \
    shapes.cpp

HEADERS += \
    mainwindow.h \
    canvas.h \
    scene.h \
    storage.h \
    shape.h \
    shapes.h
