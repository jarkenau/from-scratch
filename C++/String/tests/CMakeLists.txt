find_package(GTest REQUIRED)

add_executable(test_string test_string.cpp)

target_link_libraries(test_string
    PRIVATE
    GTest::gtest_main   
    string
)

# Let CTest discover all tests automatically
include(GoogleTest)
gtest_discover_tests(test_string)