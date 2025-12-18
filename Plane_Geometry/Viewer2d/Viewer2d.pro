QT += widgets

TEMPLATE = app

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    task10widget.cpp \
    task11widget.cpp \
    task1widget.cpp \
    task3widget.cpp \
    task5widget.cpp \
    task6widget.cpp \
    task789widget.cpp \
    task12widget.cpp \

HEADERS += \
    mainwindow.h \
    task10widget.h \
    task11widget.h \
    task1widget.h \
    task3widget.h \
    task5widget.h \
    task6widget.h \
    task789widget.h \
    task12widget.h

FORMS += \
    mainwindow.ui \
    task3widget.ui


INCLUDEPATH += ../PlaneGeometry

# путь к библиотеке (только каталог!)
LIBS += -L"C:/Users/ASUS/Desktop/Plane_Geometry/build/Desktop_Qt_6_10_1_MinGW_64_bit-Debug/PlaneGeometry/debug" -lPlaneGeometry

# Альтернативно, для простого варианта, можно добавить исходники напрямую:
SOURCES += C:/Users/ASUS/Desktop/Plane_Geometry/PlaneGeometry/task12.cpp
HEADERS += C:/Users/ASUS/Desktop/Plane_Geometry/PlaneGeometry/task12.h \
           C:/Users/ASUS/Desktop/Plane_Geometry/PlaneGeometry/point.h
