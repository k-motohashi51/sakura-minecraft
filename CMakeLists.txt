cmake_minimum_required(VERSION 3.20)

project(sakura_game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)

# ゲーム本体
add_library(sakura_core
    src/game.cpp
    src/player.cpp
    src/interaction.cpp
    src/graphics.cpp
    src/chunk.cpp
    src/world.cpp
    src/renderer3d.cpp
    src/game_hud.cpp
    src/debug_hud.cpp
    src/render_settings.cpp
    src/rasterizer.cpp
)

# GR-SAKURA共有コードはC++11互換を維持する
set_target_properties(sakura_core PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS ON
)

target_include_directories(sakura_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# PC版
add_executable(sakura_pc
    platform/pc/main.cpp
    platform/pc/sdl_input.cpp
    platform/pc/benchmark_logger.cpp
)

target_link_libraries(sakura_pc PRIVATE
    sakura_core
    SDL3::SDL3
)

# ゲームパッド確認用
add_executable(gamepad_test
    platform/pc/gamepad_test.cpp
    platform/pc/sdl_input.cpp
)

target_include_directories(gamepad_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(gamepad_test PRIVATE
    SDL3::SDL3
)

# Xbox Controller -> GR-SAKURA USB CDC bridge
add_executable(controller_bridge
    platform/pc/controller_bridge.cpp
    platform/pc/sdl_input.cpp
)

target_include_directories(controller_bridge PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(controller_bridge PRIVATE
    SDL3::SDL3
)

include(CTest)
if(BUILD_TESTING)
    add_executable(chunk_test tests/chunk_test.cpp)
    target_link_libraries(chunk_test PRIVATE sakura_core)
    add_test(NAME chunk_blocks_and_faces COMMAND chunk_test)

    add_executable(usb_input_test tests/usb_input_test.cpp)
    target_include_directories(usb_input_test PRIVATE include platform/sakura)
    set_property(TARGET usb_input_test PROPERTY CXX_STANDARD 11)
    add_test(NAME usb_input_frames_and_reboot COMMAND usb_input_test)
endif()
