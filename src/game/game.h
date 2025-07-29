//
// Created by Tykhon Korol on 06.07.25.
//

#ifndef GAME_H
#define GAME_H

#include "../settings/defs.h"
#include "public_types.h"

bool game_update();
bool game_init();
Coordinates game_get_main_player_coordinates();
const Bullet_array * game_get_bullet_array();
void game_main_player_start_move_left();
void game_main_player_stop_move_left();
void game_main_player_start_move_right();
void game_main_player_stop_move_right();
void game_close();

const Monsters_dying *game_get_monsters_green_dying();
const Monsters_array *game_get_monsters_green_array();
const Monsters_alive* game_get_monsters_green_alive();

const u8 BULLET_LENGTH;
#endif //GAME_H
