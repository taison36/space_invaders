#include "game.h"
#include "bullets.h"
#include "main_player.h"
#include "monsters.h"

bool game_handle_bullets();
void game_main_player_update();

bool game_update() {
    bool success = true;

    if (!game_handle_bullets()) {
        success = false;
    }

    game_main_player_update();


    return success;
}

bool game_handle_bullets() {
    bool success = true;

    if (!bullets_create_new(main_player_get_coordinates())) {
        fprintf(stderr, "ERROR: game_create_new_bullets");
        success = false;
    }

    bullets_movement_and_collision_check(monsters_get_monsters_green_array(), monsters_get_monsters_green_alive(), monsters_get_monsters_green_dying());

    return success;
}

void game_main_player_update() {
   main_player_loop();
}

bool game_init() {
    bool success = true;

     if (!main_player_init()) {
        success = false;
     }

    if (!bullets_init()) {
       success = false;
    }

     if (!monsters_init()) {
        success = false;
     }

    return success;
}


Coordinates game_get_main_player_coordinates() {
    return main_player_get_coordinates();
}

void game_main_player_start_move_left() {
   main_player_start_move_left();
}

void game_main_player_stop_move_left() {
    main_player_stop_move_left();
}

void game_main_player_start_move_right() {
    main_player_start_move_right();
}

void game_main_player_stop_move_right() {
    main_player_stop_move_right();
}

const Bullet_array * game_get_bullet_array() {
    return bullets_get_bullet_array();
}

const Monsters_array* game_get_monsters_green_array() {
   return monsters_get_monsters_green_array();
}

const Monsters_alive* game_get_monsters_green_alive() {
    return monsters_get_monsters_green_alive();
}

const Monsters_dying *game_get_monsters_green_dying() {
    return monsters_get_monsters_green_dying();
}

void game_close() {
    bullets_close();
    monsters_close();
    main_player_close();
}