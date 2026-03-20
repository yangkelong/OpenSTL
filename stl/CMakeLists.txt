# CMakeLists.txt for OpenSTL standalone tests
# This file compiles the four test files in the test/ directory

cmake_minimum_required(VERSION 3.15.0)

# Project definition  
project(OpenSTL_Tests
        DESCRIPTION "Standalone tests for OpenSTL"
        LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -Wall -pthread")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
    set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /EHsc")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2")
    set(CMAKE_CXX_FLAGS_DEBUG "/Od /Zi")
endif()

# Set default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Check if we're building as part of the main project
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    # Standalone build - need to fetch dependencies
    include(FetchContent)
    
    # Fetch Catch2
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.4.0
    )
    FetchContent_MakeAvailable(Catch2)
    
    # Define core library include path
    set(OPENSTL_CORE_INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/../modules/core/include")
    set(OPENSTL_TESTS_UTILS_INCLUDE "${CMAKE_CURRENT_SOURCE_DIR}/../tests/utils/include")
else()
    # Building as part of main project
    set(OPENSTL_CORE_INCLUDE "${CMAKE_SOURCE_DIR}/modules/core/include")
    set(OPENSTL_TESTS_UTILS_INCLUDE "${CMAKE_SOURCE_DIR}/tests/utils/include")
endif()

# Configure assets path
set(OPENSTL_TEST_ASSETSDIR "${CMAKE_CURRENT_SOURCE_DIR}/../tests/utils/assets/objects/")
configure_file(
    "${OPENSTL_TESTS_UTILS_INCLUDE}/openstl/tests/assets/assets_path.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/openstl/tests/assets/assets_path.h"
)

# Define test source files
set(TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/test/serialize.test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test/deserialize.test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test/disjointsets.test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/test/convert.test.cpp
)

# Create test executable
add_executable(openstl_tests ${TEST_SOURCES})

# Set include directories
target_include_directories(openstl_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENSTL_CORE_INCLUDE}
    ${OPENSTL_TESTS_UTILS_INCLUDE}
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Link libraries
target_link_libraries(openstl_tests PRIVATE
    Catch2::Catch2WithMain
)

# Enable testing
include(CTest)
include(Catch)
catch_discover_tests(openstl_tests)

# Print configuration info
message(STATUS "OpenSTL Tests Configuration:")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Core include: ${OPENSTL_CORE_INCLUDE}")
message(STATUS "  Test utils include: ${OPENSTL_TESTS_UTILS_INCLUDE}")
message(STATUS "  Assets path: ${OPENSTL_TEST_ASSETSDIR}")
