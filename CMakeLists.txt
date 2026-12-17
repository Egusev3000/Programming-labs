cmake_minimum_required(VERSION 3.20)
project(Programming_labs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
else()
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

add_executable(Programming_labs
        main.cpp
        utils.cpp
        utils.h
        lab1.cpp
        lab1.h
        lab2.cpp
        lab2.h
        lab3.cpp
        lab3.h
        lab3_task2.cpp
        lab3_task2.h
        lab3_task6.cpp
        lab3_task6.h
        lab4.cpp
        lab4.h
        Shape.cpp
        Shape.h
        Circle.cpp
        Circle.h
        Rectangle.cpp
        Rectangle.h
        Triangle.cpp
        Triangle.h
        lab5.cpp
        lab5.h
        )
