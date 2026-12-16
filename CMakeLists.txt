cmake_minimum_required(VERSION 3.10)
project(sis CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sis src/main.cpp src/database.cpp src/validation.cpp src/logger.cpp)
target_include_directories(sis PRIVATE include)
target_link_libraries(sis PRIVATE pqxx pq)

option(BUILD_TESTS "Build unit and integration tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    find_package(GTest REQUIRED)
    add_executable(sis_tests
        tests/test_validation.cpp
        tests/test_database.cpp
        src/database.cpp
        src/validation.cpp)
    target_include_directories(sis_tests PRIVATE include)
    target_link_libraries(sis_tests PRIVATE GTest::gtest_main pqxx pq)
    add_test(NAME all_tests COMMAND sis_tests)
endif()
