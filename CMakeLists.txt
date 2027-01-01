cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(HelperBotAI VERSION 0.2.0)

include(CTest)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING)
    add_executable(DesignPlanTests tests/DesignPlanTests.cpp src/DesignPlan.cpp)
    target_include_directories(DesignPlanTests PRIVATE src)
    add_test(NAME DesignPlanTests COMMAND DesignPlanTests)

    add_executable(LevelGeneratorTests tests/LevelGeneratorTests.cpp src/LevelGenerator.cpp)
    target_include_directories(LevelGeneratorTests PRIVATE src)
    add_test(NAME LevelGeneratorTests COMMAND LevelGeneratorTests)
endif()

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})
