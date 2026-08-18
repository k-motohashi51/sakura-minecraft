cmake_minimum_required(VERSION 3.20)

project(sakura_game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 CONFIG REQUIRED)

add_executable(sakura_pc
    platform/pc/main.cpp
)

target_link_libraries(sakura_pc PRIVATE SDL3::SDL3)

add_executable(gamepad_test
    platform/pc/gamepad_test.cpp
)

target_link_libraries(gamepad_test PRIVATE SDL3::SDL3)
