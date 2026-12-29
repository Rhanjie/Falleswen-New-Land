cmake_minimum_required(VERSION 3.25)
project(Falleswen LANGUAGES C CXX)

find_package(SFML 2.6 COMPONENTS system window graphics audio CONFIG REQUIRED)
find_package(Lua REQUIRED)
find_package(sol2 CONFIG REQUIRED)
find_package(Threads REQUIRED)
find_package(OpenGL REQUIRED)

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS source/*.cpp source/*.h)

add_executable(Falleswen ${GAME_SOURCES})
target_compile_features(Falleswen PRIVATE cxx_std_17)
target_include_directories(Falleswen PRIVATE ${LUA_INCLUDE_DIR})
target_link_libraries(Falleswen PRIVATE
        sfml-system sfml-window sfml-graphics sfml-audio
        ${LUA_LIBRARIES} sol2::sol2 Threads::Threads OpenGL::GL)

if(MSVC)
    target_compile_options(Falleswen PRIVATE /utf-8 /bigobj /permissive- /MP)
    target_compile_definitions(Falleswen PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX)
endif()