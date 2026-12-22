cmake_minimum_required(VERSION 3.16)
project(pan_seminars LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(seminar2)
add_subdirectory(seminar3)
add_subdirectory(seminar4)
add_subdirectory(seminar5)
add_subdirectory(seminar6)
add_executable(semester_variant5 semester_variant5/DZ.cpp)
