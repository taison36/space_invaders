//
// Created by Tykhon Korol on 12.07.25.
//

#ifndef PUBLIC_TYPES_H
#define PUBLIC_TYPES_H
#include "../settings/defs.h"

typedef struct Coordinates {
    f64 x;
    f64 y;
} Coordinates;

typedef struct Bullet {
    Coordinates coordinates;
} Bullet;

typedef struct Bullet_array {
    Bullet *bullets;
    u32 *time_since_last_movement;
    u16 time_frame_duration;
    u32 quantity;
    u32 capacity;
} Bullet_array;

typedef struct Monster {
    Coordinates coordinates;
    i32 hp;
} Monster;

typedef struct Monsters_array {
    Monster *monsters;
    u16 capacity;
} Monsters_array;

typedef struct Monsters_alive {
    u32 *time_since_last_shoot;
    u16 *indexes;
    u16 time_shoot_duration;
    u16 quantity;
    u16 capacity;
} Monsters_alive;

typedef struct Monsters_dying {
    u32 *time_since_last_frame;
    u16 *indexes;
    u16 *animation_frames;
    u16 time_frame_duration;
    u16 quantity;
    u16 capacity;
} Monsters_dying;

#endif //PUBLIC_TYPES_H
