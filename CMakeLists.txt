cmake_minimum_required(VERSION 3.10)

project(PilotTrainer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(pilot_trainer
    src/main.cpp
    src/aircraft.cpp
    src/instruments.cpp
)
