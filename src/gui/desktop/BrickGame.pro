QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    ../../brick_game/snake/model/model.cpp \
    ../../brick_game/snake/controller/controller.cpp \
    ../../brick_game/tetris/figures.c \
    ../../brick_game/tetris/fsm.c \
    ../../brick_game/tetris/tetris.c \
    snakewidget.cpp \
    tetriswidget.cpp

HEADERS += \
    mainwindow.h \
    ../../brick_game/snake/model/model.h \
    ../../brick_game/snake/controller/controller.h \
    ../../brick_game/library_specification.h \
    ../../brick_game/tetris/inc/figures.h \
    ../../brick_game/tetris/inc/fsm.h \
    ../../brick_game/tetris/inc/objects.h \
    ../../brick_game/tetris/inc/tetris.h \
    snakewidget.h \
    tetriswidget.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
