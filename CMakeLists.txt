cmake_minimum_required(VERSION 3.29)
project(TAREA3_P3)

set(CMAKE_CXX_STANDARD 20)

add_executable(TAREA3_P3 main.cpp
        Entity.cpp
        Entity.h
        CommandCenter.cpp
        CommandCenter.h
)
