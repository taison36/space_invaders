//
// Created by Tykhon Korol on 06.07.25.
//

#ifndef GAME_H
#define GAME_H

#include "defs.h"
typedef struct Coordinates {
    u32 x;
    u32 y;
} Coordinates;

typedef struct Bullet {
    Coordinates coordinates;
} Bullet;

typedef struct Bullet_array {
    Bullet *bullets;
    u32 quantity;
    u32 capacity;
} Bullet_array;

bool game_core();
bool game_init();
Coordinates game_get_main_player_coordinates();
Bullet_array *game_get_bullet_array();

const u32 BULLET_LENGTH;
#endif //GAME_H
