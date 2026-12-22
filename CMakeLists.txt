cmake_minimum_required(VERSION 4.4)

# Shared helpers from plib-cmake. This must run before project().
include(FetchContent)
FetchContent_Declare(plib_cmake
    GIT_REPOSITORY https://github.com/MagnierHugo/plib-cmake.git
    GIT_TAG        v0.1.1
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(plib_cmake)
FetchContent_GetProperties(plib_cmake SOURCE_DIR PLIB_CMAKE_DIR)
list(APPEND CMAKE_MODULE_PATH "${PLIB_CMAKE_DIR}/cmake")

include(PlibSetup)
project(plib_math VERSION 0.1.0 LANGUAGES CXX)
include(PlibLibrary)

plib_require(utils v0.1.0)
plib_add_library(math
    DEPENDS
        utils
    MODULES
        modules/math.cppm
        modules/tensor.cppm
)

plib_add_tests(math
    SOURCES        tests/test_header.cpp
    MODULE_SOURCES tests/test_module.cpp)

plib_add_benchmarks(math SOURCES bench/bench.cpp)
