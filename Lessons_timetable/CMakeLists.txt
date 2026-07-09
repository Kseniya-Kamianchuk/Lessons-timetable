cmake_minimum_required(VERSION 3.16)

project(Lessons_timetable VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Test)

set(MODEL_SOURCES
    timetablemodel.h
    timetablemodel.cpp
)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Lessons_timetable
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        ${MODEL_SOURCES}
    )
else()
    if(ANDROID)
        add_library(Lessons_timetable SHARED ${PROJECT_SOURCES} ${MODEL_SOURCES})
    else()
        add_executable(Lessons_timetable ${PROJECT_SOURCES} ${MODEL_SOURCES})
    endif()
endif()

target_link_libraries(Lessons_timetable PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Lessons_timetable)
endif()

set_target_properties(Lessons_timetable PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

enable_testing()

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Lessons_timetable_Tests
        tst_timetable.cpp
        ${MODEL_SOURCES}
    )
else()
    add_executable(Lessons_timetable_Tests
        tst_timetable.cpp
        ${MODEL_SOURCES}
    )
endif()

target_link_libraries(Lessons_timetable_Tests PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Test
)

add_test(NAME Lessons_timetable_Tests COMMAND Lessons_timetable_Tests)

include(GNUInstallDirs)
install(TARGETS Lessons_timetable
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Lessons_timetable)
    qt_finalize_executable(Lessons_timetable_Tests)
endif()
