cmake_minimum_required(VERSION 3.25)
project(Falleswen LANGUAGES C CXX)

find_package(SFML 2.6 COMPONENTS system window graphics audio CONFIG REQUIRED)
find_package(Lua REQUIRED)
find_package(sol2 CONFIG REQUIRED)
find_package(Threads REQUIRED)
find_package(OpenGL REQUIRED)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS source/*.cpp source/*.h)
list(REMOVE_ITEM GAME_SOURCES ${CMAKE_SOURCE_DIR}/source/main.cpp)

# Separate game core (to use for main build target and unit tests)
add_library(FalleswenCore STATIC ${GAME_SOURCES})
target_compile_features(FalleswenCore PUBLIC cxx_std_17)
target_include_directories(FalleswenCore PUBLIC source ${LUA_INCLUDE_DIR})
target_link_libraries(FalleswenCore PUBLIC
        sfml-system sfml-window sfml-graphics sfml-audio
        ${LUA_LIBRARIES} sol2::sol2 Threads::Threads OpenGL::GL)

if(MSVC)
    target_compile_options(FalleswenCore PUBLIC /utf-8 /bigobj /permissive- /MP)
    target_compile_definitions(FalleswenCore PUBLIC _CRT_SECURE_NO_WARNINGS NOMINMAX)
endif()

# Main build target
add_executable(Falleswen source/main.cpp)
target_link_libraries(Falleswen PRIVATE FalleswenCore)

# Unit Tests
enable_testing()
find_package(doctest CONFIG REQUIRED)
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(FalleswenTests ${TEST_SOURCES})
target_link_libraries(FalleswenTests PRIVATE FalleswenCore doctest::doctest)
add_test(NAME FalleswenTests COMMAND FalleswenTests)