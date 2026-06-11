cmake_minimum_required(VERSION 4.0)
project(elevator)

set(CMAKE_CXX_STANDARD 20)

add_executable(elevator main.cpp
        Elevator.cpp
        Elevator.h
        List.cpp
        List.h
        Node.cpp
        Node.h
        Request.cpp
        Request.h)
