cmake_minimum_required(VERSION 3.30)
project(Multithreaded_Academic_Simulator)

set(CMAKE_CXX_STANDARD 20)

add_executable(Multithreaded_Academic_Simulator main.cpp
        Professor.hpp
        Student.cpp
        Student.hpp)
