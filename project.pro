TEMPLATE = app
TARGET = project

QT += core gui widgets

QMAKE_CXXFLAGS += -std=c++17 -O2 -Wall -Wextra -pedantic
QMAKE_LFLAGS += -O2

CONFIG += release

HEADERS += \
    src/main_window.h \
    src/canvas_widget.h \
    src/shape.h \
    src/line.h \
    src/triangle.h \
    src/rectangle.h \
    src/square.h \
    src/connect_line.h \
    src/interface_command.h \
    src/command_parser.h \
    src/shape_manager.h \
    src/create_line.h \
    src/create_triangle.h \
    src/create_rectangle.h \
    src/create_square.h \
    src/connect_command.h

SOURCES += \
    src/main.cpp \
    src/main_window.cpp \
    src/canvas_widget.cpp \
    src/line.cpp \
    src/triangle.cpp \
    src/rectangle.cpp \
    src/command_parser.cpp \
    src/shape_manager.cpp \
    src/create_line.cpp \
    src/create_triangle.cpp \
    src/create_rectangle.cpp \
    src/create_square.cpp \
    src/connect_command.cpp

# Вся сборка и бинарник внутри build
DESTDIR = build
QMAKE_STASH = build/.qmake.stash

# Все временные файлы внутри build
OBJECTS_DIR = build/obj
MOC_DIR     = build/moc
RCC_DIR     = build/rcc
UI_DIR      = build/ui

# Создаём build перед сборкой
QMAKE_EXTRA_TARGETS += make_build_dir
make_build_dir.target = build
make_build_dir.commands = mkdir -p build build/obj build/moc build/rcc build/ui
PRE_TARGETDEPS += build

# Убираем стандартные clean правила Qt
QMAKE_CLEAN =

QMAKE_EXTRA_TARGETS += run
run.target = run
run.commands = ./build/project


# Полное удаление папки build
clean.commands = rm -rf build
