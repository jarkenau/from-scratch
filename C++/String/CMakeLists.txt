cmake_minimum_required(VERSION 3.22...3.29)

project(
    CustomStringClass
    VERSION 1.0
    DESCRIPTION "Custom string class implementation"
    LANGUAGES CXX
)

add_library(string string.cpp)
target_compile_features(string PRIVATE cxx_std_17)

add_executable(main main.cpp)
target_compile_features(main PRIVATE cxx_std_17)
target_link_libraries(main PRIVATE string)
