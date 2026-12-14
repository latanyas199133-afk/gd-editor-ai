cmake_minimum_required(VERSION 3.21)
project(GDEditorAI VERSION 0.3.0)

include($ENV{GEODE_SDK}/cmake/Geode.cmake)

add_library(${PROJECT_NAME} SHARED src/main.cpp)
setup_geode_mod(${PROJECT_NAME})
