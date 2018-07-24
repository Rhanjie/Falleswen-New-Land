cmake_minimum_required(VERSION 3.10)

# Project name
project(izoGame)
set(EXECUTABLE_NAME izoGame)

# Directories
set(DIR_SOURCE source)
set(DIR_BIN bin)

# C++17
set(CMAKE_CXX_STANDARD 17)
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17")

# EXE
file(GLOB ALL_SOURCE_FILES
    "${DIR_SOURCE}/*.h"
    "${DIR_SOURCE}/*.cpp"
    "${DIR_SOURCE}/utilities/*.h"
    "${DIR_SOURCE}/utilities/*.cpp"
    "${DIR_SOURCE}/utilities/graphics/*.h"
    "${DIR_SOURCE}/utilities/graphics/*.cpp"
    "${DIR_SOURCE}/stages/*.h"
    "${DIR_SOURCE}/stages/*.cpp"
    "${DIR_SOURCE}/maps/*.h"
    "${DIR_SOURCE}/maps/*.cpp"
    "${DIR_SOURCE}/maps/tiles/*.h"
    "${DIR_SOURCE}/maps/tiles/*.cpp"
    "${DIR_SOURCE}/maps/objects/*.h"
    "${DIR_SOURCE}/maps/objects/*.cpp"
)
add_executable(${EXECUTABLE_NAME} ${ALL_SOURCE_FILES})
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_LIST_DIR}/${DIR_BIN})

# SFML
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake-modules" ${CMAKE_MODULE_PATH})
include(${CMAKE_CURRENT_LIST_DIR}/cmake-modules/Config.cmake)
include_directories("${CMAKE_CURRENT_LIST_DIR}/${SFML_ROOT}/include")
find_package(SFML COMPONENTS system window graphics network audio)
if(SFML_FOUND)
    include_directories(${SFML_INCLUDE_DIR})
    target_link_libraries(${EXECUTABLE_NAME} ${SFML_LIBRARIES})
endif()
