cmake_minimum_required(VERSION 3.29)
project(semestralka)

set(CMAKE_CXX_STANDARD 20)

add_executable(semestralka
        word_manager.cpp
        ui_console.cpp
        ui_console.h
        word_manager.h
        main.cpp)
set(CMAKE_EXE_LINKER_FLAGS "-static")

configure_file(${CMAKE_SOURCE_DIR}/easy_words.txt ${CMAKE_BINARY_DIR}/easy_words.txt COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/normal_words.txt ${CMAKE_BINARY_DIR}/normal_words.txt COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/hard_words.txt ${CMAKE_BINARY_DIR}/hard_words.txt COPYONLY)