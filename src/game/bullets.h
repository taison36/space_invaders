//
// Created by Tykhon Korol on 12.07.25.
//

#ifndef BULLETS_H
#define BULLETS_H
#include "public_types.h"
#include "../settings/defs.h"

void bullets_move_all(void);
bool bullets_create_new(const Coordinates main_player_coordinates);
bool bullets_init(void);
const Bullet_array * bullets_get_bullet_array(void);
#endif //BULLETS_H
