cmake_minimum_required(VERSION 3.25)

project(PocketCore VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
option(POCKETCORE_BUILD_TESTS "Build PocketCore tests" ${BUILD_TESTING})

add_library(pocketcore_core
    src/core/cpu/Alu.cpp
    src/core/cpu/Registers.cpp
    src/core/emulator/Emulator.cpp
)

target_include_directories(pocketcore_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(pocketcore_core PUBLIC cxx_std_20)

add_executable(PocketCore src/main.cpp)
target_link_libraries(PocketCore PRIVATE pocketcore_core)

if(MSVC)
    target_compile_options(pocketcore_core PRIVATE /W4 /permissive-)
    target_compile_options(PocketCore PRIVATE /W4 /permissive-)
else()
    target_compile_options(pocketcore_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(PocketCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(POCKETCORE_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.0
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(pocketcore_tests
        tests/core/cpu/CpuTests.cpp
        tests/core/emulator/EmulatorTests.cpp
    )
    target_link_libraries(pocketcore_tests PRIVATE pocketcore_core Catch2::Catch2WithMain)
    add_test(NAME pocketcore_tests COMMAND pocketcore_tests)
endif()
