cmake_minimum_required(VERSION 4.0)
project(Runner)

set(CMAKE_CXX_STANDARD 20)

enable_language(RC)

add_executable(Runner WIN32
        main.cpp
        resources.rc)

set_target_properties(Runner PROPERTIES OUTPUT_NAME "runner")