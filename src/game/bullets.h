//
// Created by Tykhon Korol on 12.07.25.
//

#ifndef BULLETS_H
#define BULLETS_H

#include "public_types.h"
#include "../settings/defs.h"
#include "monsters.h"

#define BULLET_CREATION_INTERVAL 300
#define BULLET_MOVEMENT_INTERVAL 300

void bullets_p_movement_and_collision_check(u32 delta_time, const Monsters_array *monsters_array,const Monsters_alive *monsters_alive);
bool bullets_create_new(const Coordinates main_player_coordinates);
bool bullets_init(void);
const Bullet_array * bullets_get_bullet_array(void);
void bullets_close(void);
void bullets_player_shooting_start();
void bullets_player_shooting_stop();
bool bullets_loop(u32 delta_time);
#endif //BULLETS_H
