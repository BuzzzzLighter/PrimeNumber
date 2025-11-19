cmake_minimum_required(VERSION 3.20)
project(ThirdTask LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(extern/googletest)

enable_testing()

add_executable(ThirdTask
    main.cpp
    PrimeNumber.cpp
    PrimeNumber.h
)

add_executable(ThirdTask_tests
    tests.cpp
    PrimeNumber.cpp
    PrimeNumber.h
)

target_link_libraries(ThirdTask_tests
    GTest::gtest
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(ThirdTask_tests)
