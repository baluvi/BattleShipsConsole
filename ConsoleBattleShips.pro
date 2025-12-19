QT -= gui
CONFIG += c++11 console
CONFIG -= app_bundle

# Убедитесь, что файлы перечислены только один раз
SOURCES += \
    main.cpp \
    game.cpp \
    player.cpp \
    board.cpp \
    ship.cpp \
    aiplayer.cpp \
    gamesettings.cpp \
    shipfactory.cpp

HEADERS += \
    game.h \
    player.h \
    board.h \
    ship.h \
    aiplayer.h \
    gamesettings.h \
    shipfactory.h
