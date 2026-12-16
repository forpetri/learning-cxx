cmake_minimum_required(VERSION 3.16)
project(learning-cxx LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8 /W3)
else()
    add_compile_options(-Wall)
endif()

find_package(Threads REQUIRED)

add_subdirectory(exercises EXCLUDE_FROM_ALL)

add_library(test STATIC learn/test.cpp)
target_compile_definitions(test
    PUBLIC
        __CMAKE__=1
    PRIVATE
        __CMAKE_COMMAND__="${CMAKE_COMMAND}"
        __CMAKE_SOURCE_DIR__="${CMAKE_SOURCE_DIR}"
        __CMAKE_BUILD_DIR__="${CMAKE_BINARY_DIR}"
        __CMAKE_EXERCISES_BIN_DIR__="${CMAKE_BINARY_DIR}/exercises"
        __CMAKE_EXE_SUFFIX__="${CMAKE_EXECUTABLE_SUFFIX}"
        __CMAKE_CONFIG__="$<CONFIG>"
)

add_executable(learn learn/learn.cpp)
target_link_libraries(learn PRIVATE test)

add_executable(summary learn/summary.cpp)
target_link_libraries(summary PRIVATE test Threads::Threads)
