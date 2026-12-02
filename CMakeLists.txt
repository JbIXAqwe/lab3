cmake_minimum_required(VERSION 3.14)
project(ArithmeticParser LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ArithmeticParser src/TArithmetic.cpp)
target_include_directories(ArithmeticParser PUBLIC include)
if(MSVC)
    target_compile_options(ArithmeticParser PRIVATE /utf-8)
endif()

add_executable(ArithmeticApp src/main.cpp)
target_link_libraries(ArithmeticApp PRIVATE ArithmeticParser)

include(CTest)
if(BUILD_TESTING)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googletest
        URL https://codeload.github.com/google/googletest/zip/03597a01ee50ed33e9dfd640b249b4be3799d395
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(ArithmeticTests tests/tests.cpp)
    target_link_libraries(ArithmeticTests PRIVATE ArithmeticParser GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(ArithmeticTests)
endif()
