cmake_minimum_required(VERSION 4.1)
project(Fm)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Fm
        17_1_04main.cpp
        17_1_04task.cpp
        os_file.h)
