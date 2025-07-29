//
// Created by Tykhon Korol on 12.07.25.
//

#ifndef MAIN_PLAYER_H
#define MAIN_PLAYER_H
#include "public_types.h"
#include "../settings/defs.h"

bool main_player_init();
void main_player_start_move_left();
void main_player_start_move_right();
Coordinates main_player_get_coordinates();
void main_player_stop_move_left();
void main_player_stop_move_right();
void main_player_loop();
void main_player_close();
#endif //MAIN_PLAYER_H
