cmake_minimum_required(VERSION 3.16)
project(SpaceInvaders LANGUAGES C)

find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED  ON)
set(CMAKE_C_FLAGS_DEBUG "-g -O0")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_executable(game src/main.c
        src/settings/defs.h
        src/graphics/graphics.c
        src/graphics/graphics.h
        src/events/events.c
        src/events/events.h
        src/game/game.c
        src/game/game.h
        src/settings/settings.h
        src/game/bullets.c
        src/game/bullets.h
        src/game/public_types.h
        src/game/monsters.c
        src/game/monsters.h
        src/game/main_player.c
        src/game/main_player.h)

target_link_libraries(game PRIVATE SDL2::SDL2 SDL2_image::SDL2_image)
