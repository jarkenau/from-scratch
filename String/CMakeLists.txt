cmake_minimum_required(VERSION 3.22...3.29)

project(
    StringClass
    VERSION 1.0
    LANGUAGES CXX
)

option(ENABLE_TESTS "Build tests" ON)

find_package(GTest REQUIRED)

add_library(string src/string.cpp)

target_include_directories(string
    PUBLIC
    $<INSTALL_INTERFACE:include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_options(string
    PRIVATE
    -Wall
    -Wextra
)

target_compile_features(string
    PUBLIC
    cxx_std_11
)

if(ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

add_executable(main main.cpp)
target_link_libraries(main PRIVATE string)
