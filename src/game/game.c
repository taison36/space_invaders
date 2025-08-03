#include "game.h"
#include "bullets.h"
#include "main_player.h"
#include "monsters.h"

void game_main_player_update();

bool game_update(const u32 delta_time) {

    if (!bullets_loop(delta_time)) {
       return false;
    };

    game_main_player_update();

    return true;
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

void game_destroy_dying_green_monster(const u16 monster_to_destroy_index) {
    monsters_destroy_dying_green_monster(monster_to_destroy_index);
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

const Bullet_array * game_get_player_bullets_array() {
    return bullets_get_player_bullet_array();
}

const Bullet_array * game_get_g_monster_bullets_array() {
    return bullets_get_g_monster_bullet_array();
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

void game_player_shooting_start() {
    bullets_player_shooting_start();
}

void game_player_shooting_stop() {
    bullets_player_shooting_stop();
}

void game_close() {
    bullets_close();
    monsters_close();
    main_player_close();
}