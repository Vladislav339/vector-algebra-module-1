cmake_minimum_required(VERSION 3.20)
project(lesson_10_5 VERSION 0.0.1 DESCRIPTION "Vector algebra module" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Python COMPONENTS Interpreter Development REQUIRED)

add_subdirectory(libs/pybind11)

pybind11_add_module(lesson_10_5 src/main.cpp)

message(STATUS "Python found: ${Python_EXECUTABLE}")
