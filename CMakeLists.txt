cmake_minimum_required(VERSION 3.20)
project(EmuCutCore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS "-Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -DNDEBUG")

find_package(Threads REQUIRED)

include_directories(include)

add_executable(emucut
    src/main.cpp
    src/Graph.cpp
    src/Partitioner.cpp
    src/Scheduler.cpp
)

target_link_libraries(emucut PRIVATE Threads::Threads)
