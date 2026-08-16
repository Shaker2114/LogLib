cmake_minimum_required(VERSION 3.23)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/lib")

set(CMAKE_CXX_COMPILER   g++ CACHE STRING "")
set(CMAKE_CXX_EXTENSIONS OFF CACHE BOOL "")

project(LogLib CXX)

option(LOG_LIB_BUILD_TESTING "Build log library tests" OFF)
option(BUILD_SHARED_LIBS "Off - static; On - shared" OFF)

if(LOG_LIB_BUILD_TESTING)
    enable_testing()
endif()

set(LIB_TARGET_NAME "${PROJECT_NAME}-1")
set(TEST_APP_TARGET_NAME "${PROJECT_NAME}-TestApp-2")
set(STAT_APP_TARGET_NAME "${PROJECT_NAME}-StatApp-3")

add_subdirectory(log_lib_1)
add_subdirectory(test_app_2)
add_subdirectory(stat_app_3)
