cmake_minimum_required(VERSION 3.16)
project(aplikasi_ujian LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(aplikasi_ujian
    main.cpp
    soal.h
    kuis.h
    IdentitasWidget.h
    UjianWidget.h
    HasilWidget.h
    AdminLoginWidget.h
    AdminLoginWidget.cpp
    AdminDashboardWidget.h
    AdminDashboardWidget.cpp
)

target_link_libraries(aplikasi_ujian PRIVATE Qt6::Widgets)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/soal.txt ${CMAKE_CURRENT_BINARY_DIR}/soal.txt COPYONLY)
