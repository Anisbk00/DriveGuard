Cmake_minimum_required(VERSION 3.20)


project(DriveGuard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDAR_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(driveguard_core STATIC 
    src/DriveController.cpp
    src/DriveRuntime.cpp
    src/FaultDetector.cpp
    src/FaultManager.cpp
    src/MotorSimulator.cpp
    src/ScenarioLoader.cpp
    src/ScenarioSource.cpp
    src/TelemetryQueue.cpp
    src/PerformanceMonitor.cpp
)

target_include_directories(driveguard_core PUBLIC include)

target_include_directories(driveguard_core PUBLIC Threads::threads)

add_executable(driveguard main.cpp)

target_link_libraries(driveguard PRIVATE driveguard_core)




enable_testing()

find_package(Gtest CONFIG REQUIRED)

add_executable(driveguard_tests tests/DriveControllerTests.cpp 
    tests/RegressionTests.cpp 
    tests/TelemetryQueueTests.cpp 
    tests/PerformanceTests.cpp
)

target_link_libraries(driveguard_tests PRIVATE driveguard_core GTest::gtest_main)

include(GoogleTest)

gtest_discover_tests(driveguard_tests WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})


find_package(Threads REQUIRED)
target_include_directories(driveguard_core PUBLIC Threads::Threads)

add_executable(driveguard_threaded threaded_main.cpp)
target_link_libraries(driveguard_threaded PRIVATE driveguard_core)

add_executable(driveguard_benchmark 
    benchmark_main.cpp
)

target_link_libraries(driveguard_benchmark PRIVATE
    driveguard_core
)


