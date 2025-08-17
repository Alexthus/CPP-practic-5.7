cmake_minimum_required(VERSION 3.27)
project(
    lesson5                    
    VERSION 1.0
    DESCRIPTION "Fifth project"
    LANGUAGES CXX
)   
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_BUILD_TYPE Debug)

add_executable(lesson5)

set(sources
    src/CarClass.cpp
    )

target_sources(lesson5 PRIVATE ${sources})