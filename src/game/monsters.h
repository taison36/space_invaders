//
// Created by Tykhon Korol on 12.07.25.
//
#ifndef MONSTERS_H
#define MONSTERS_H
#include "public_types.h"
#include "../settings/defs.h"

const Monsters_array* monsters_get_monsters_green_array(void);
const Monsters_alive* monsters_get_monsters_green_alive(void);
const Monsters_dying* monsters_get_monsters_green_dying(void);
void monsters_kill_green_monster(const u16 monster_alive_index);
void monsters_destroy_dying_green_monster(const u16 monster_to_destroy_index);

bool monsters_init(void);
void monsters_close();
#endif //MONSTERS_H
