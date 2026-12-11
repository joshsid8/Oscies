cmake_minimum_required(VERSION 3.24)
project(cpp_synth)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(cpp_synth main.cpp
        main.cpp
        oscy.cpp
        oscy.h
        voyss.cpp
        voyss.h
        ui.cpp
        ui.h)
target_link_libraries(cpp_synth PRIVATE raylib)