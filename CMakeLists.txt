cmake_minimum_required(VERSION 3.15)
project(SimulareMisiuneSpatiala VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(headers)

file(GLOB SURSE_MECANISME "src/*.cpp")

add_executable(program_misiune main.cpp ${SURSE_MECANISME})