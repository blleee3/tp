cmake_minimum_required(VERSION 3.14)
project(laba6 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(laba6
    main.cpp
    TransferService.cpp
    TransferServiceTest.cpp
)
target_link_libraries(laba6 GTest::gtest GTest::gmock)
