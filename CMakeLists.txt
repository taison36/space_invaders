cmake_minimum_required(VERSION 3.16)
project(SpaceInvaders LANGUAGES C)

find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED  ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_executable(game src/main.c
        src/defs.h
        src/graphics/graphics.c
        src/graphics/graphics.h
        src/events.c
        src/events.h
        src/game.c
        src/game.h
        src/settings.h
        src/settings.c)

target_link_libraries(game PRIVATE SDL2::SDL2 SDL2_image::SDL2_image)
