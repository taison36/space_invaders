//
// Created by Tykhon Korol on 12.07.25.
//
#ifndef MONSTERS_H
#define MONSTERS_H
#include "public_types.h"
#include "../settings/defs.h"
#include "../settings/settings.h"

const Monsters_array* monsters_get_monsters_green_array(void);
const Monsters_alive* monsters_get_monsters_green_alive(void);
bool monsters_init(void);
#endif //MONSTERS_H
