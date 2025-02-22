cmake_minimum_required(VERSION 3.12)

# Project name
project(Falleswen DESCRIPTION "New Land" VERSION "0.4")
set(EXECUTABLE_NAME Falleswen)

# Directories
set(DIR_SOURCE source)
set(DIR_BIN bin)

# C++17
set(CMAKE_CXX_STANDARD 17)
#set(GCC_COVERAGE_COMPILE_FLAGS "-D_GLIBCXX_DEBUG")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${GCC_COVERAGE_COMPILE_FLAGS}")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -pthread")

# EXE
file(GLOB ALL_SOURCE_FILES
    "${DIR_SOURCE}/*"
    "${DIR_SOURCE}/utilities/*"
    "${DIR_SOURCE}/utilities/external/*"
    "${DIR_SOURCE}/utilities/graphics/*"
    "${DIR_SOURCE}/utilities/pathfinding/*"
    "${DIR_SOURCE}/utilities/pathfinding/dijkstra/*"
    "${DIR_SOURCE}/utilities/pathfinding/astar/*"
    "${DIR_SOURCE}/utilities/pathfinding/hpastar/*"
    "${DIR_SOURCE}/utilities/pathfinding/flowfield/*"
    "${DIR_SOURCE}/stages/*"
    "${DIR_SOURCE}/systems/*"
    "${DIR_SOURCE}/userInterface/*"
    "${DIR_SOURCE}/maps/*"
    "${DIR_SOURCE}/maps/tiles/*"
    "${DIR_SOURCE}/maps/objects/*"
    "${DIR_SOURCE}/maps/objects/people/*"
    "${DIR_SOURCE}/maps/objects/people/tasks/*"
    "${DIR_SOURCE}/maps/objects/buildings/*"
    "${DIR_SOURCE}/gui/*"
    "${DIR_SOURCE}/gui/hud/*"
    "${DIR_SOURCE}/players/*"
    "${DIR_SOURCE}/players/behaviours/*"
)

add_executable(${EXECUTABLE_NAME} ${ALL_SOURCE_FILES}
        source/utilities/pathfinding/hpastar/HPAStar.cpp
        source/utilities/pathfinding/hpastar/HPAStar.h)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_LIST_DIR}/${DIR_BIN})
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake-modules" ${CMAKE_MODULE_PATH})
include(${CMAKE_CURRENT_LIST_DIR}/cmake-modules/Config.cmake)

# Filesystem
target_link_libraries(${EXECUTABLE_NAME} stdc++fs)

# SFML
find_package(SFML COMPONENTS system window graphics network audio)
if(SFML_FOUND)
    include_directories(${SFML_INCLUDE_DIR})
    target_link_libraries(${EXECUTABLE_NAME} ${SFML_LIBRARIES})
else()
    include_directories("${CMAKE_CURRENT_LIST_DIR}/${SFML_ROOT}/include")
    target_link_libraries(${EXECUTABLE_NAME} ${SFML_LIBRARIES})
endif()

# OpenGL
find_package(OpenGL REQUIRED)
target_link_libraries(${EXECUTABLE_NAME} ${OPENGL_LIBRARIES})

# LUA
find_package(Lua REQUIRED)
if(LUA_FOUND)
    include_directories(${LUA_INCLUDE_DIR})
    target_link_libraries(${EXECUTABLE_NAME} ${LUA_LIBRARIES})
else()
    include_directories(${LUA_ROOT})
    target_link_libraries(${EXECUTABLE_NAME} ${LUA_LIBRARIES})
endif()

# Sol2 Library
include_directories(${SOL2_ROOT})

# -ldl library
target_link_libraries(${EXECUTABLE_NAME} ${CMAKE_DL_LIBS})
