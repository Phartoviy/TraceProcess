cmake_minimum_required(VERSION 3.5)

project(TraceProcessFVersion VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt5 REQUIRED COMPONENTS Widgets Charts)
find_package(Qt5 REQUIRED COMPONENTS Widgets Charts)


set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        manager/processmanager.h
        manager/processmanager.cpp
        resources.qrc
)

add_executable(PhoinTraceProcess ${PROJECT_SOURCES})
target_link_libraries(PhoinTraceProcess PRIVATE Qt5::Widgets Qt5::Charts)

install(TARGETS PhoinTraceProcess
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
