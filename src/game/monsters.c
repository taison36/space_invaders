#include "monsters.h"
#include "bullets.h"

#define DYING_MONSTER_TIME_FRAME_DURATION 40
Monsters_array *monsters_green_array = NULL;
Monsters_alive *monsters_green_alive = NULL;
Monsters_dying *monsters_green_dying = NULL;

void monsters_green_generate() {
    assert(monsters_green_alive->quantity == 0); // generate new monsters only when all dead
    assert(monsters_green_array->capacity > MONSTERS_AMOUNT_ON_LINE); // the amount of the monsters on the line is not changed during the game, so capacity must be always greater

    for (i32 i = 0; i < MONSTERS_AMOUNT_ON_LINE; i++) {
        monsters_green_array->monsters[i].coordinates.x = MONSTERS_Y_PADDING / 2 + i * (MONSTERS_WIDTH + MONSTERS_Y_PADDING);
        monsters_green_array->monsters[i].hp = 100;
        monsters_green_alive->indexes[monsters_green_alive->quantity++] = i;
    }
}

bool monsters_green_init() {
    monsters_green_array = malloc(sizeof(Monsters_array));
    if (monsters_green_array == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_array\n");
        return false;
    }

    monsters_green_array->capacity = 15;
    monsters_green_array->monsters = malloc(sizeof(Monster) * monsters_green_array->capacity);
    if (monsters_green_array->monsters == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_array->monsters\n");
        return false;
    }

    for (int i = 0; i < monsters_green_array->capacity; i++) {
        monsters_green_array->monsters[i].coordinates.x = 0;
        monsters_green_array->monsters[i].coordinates.y = MONSTERS_GREEN_Y;
        monsters_green_array->monsters[i].hp = 0;
    }

    monsters_green_alive = malloc(sizeof(Monsters_alive));
    if (monsters_green_alive == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_alive\n");
        return false;
    }

    monsters_green_alive->capacity = 15;
    monsters_green_alive->quantity = 0;
    monsters_green_alive->time_shoot_duration = BULLET_CREATION_INTERVAL * 1.5;
    monsters_green_alive->indexes= malloc(sizeof(u16) * monsters_green_alive->capacity);
    if (monsters_green_alive->indexes == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_green_alive->indexes\n");
        return false;
    }
    monsters_green_alive->time_since_last_shoot = malloc(sizeof(u32) * monsters_green_alive->capacity);
    if (monsters_green_alive->time_since_last_shoot == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_green_alive->time_since_last_shoot\n");
        return false;
    }


    monsters_green_dying= malloc(sizeof(Monsters_dying));
    monsters_green_dying->time_frame_duration = DYING_MONSTER_TIME_FRAME_DURATION;
    monsters_green_dying->capacity = 15;
    monsters_green_dying->quantity = 0;
    monsters_green_dying->indexes= malloc(sizeof(u16) * monsters_green_dying->capacity);
    if (monsters_green_dying->indexes == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_green_dying->indexes\n");
        return false;
    }
    monsters_green_dying->animation_frames = malloc(sizeof(u16) * monsters_green_dying->capacity);
    if (monsters_green_dying->animation_frames == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_green_dying->animation_frames\n");
        return false;
    }

    monsters_green_dying->time_since_last_frame = malloc(sizeof(u32) * monsters_green_dying->capacity);
    if (monsters_green_dying->time_since_last_frame == NULL) {
        fprintf(stderr, "ERROR: couldn't malloc to monsters_green_dying->time_rendered_frame\n");
        return false;
    }


    monsters_green_generate();

    return true;
}

void monsters_kill_green_monster(const u16 monster_alive_index) {
    assert(monsters_green_alive->quantity < monsters_green_alive->capacity); // asserting this because monsters are never reallocated
    monsters_green_dying->indexes[monsters_green_dying->quantity] = monsters_green_alive->indexes[monster_alive_index];
    monsters_green_dying->time_since_last_frame[monsters_green_dying->quantity] = 0;
    monsters_green_dying->animation_frames[monsters_green_dying->quantity++] = 0;

    monsters_green_alive->indexes[monster_alive_index] = monsters_green_alive->indexes[monsters_green_alive->quantity-1];
    monsters_green_alive->time_since_last_shoot[monster_alive_index] = monsters_green_alive->time_since_last_shoot[monsters_green_alive->quantity-1];
    monsters_green_alive->quantity--;
}

void monsters_destroy_dying_green_monster(const u16 monster_to_destroy_index) {
    monsters_green_dying->indexes[monster_to_destroy_index] = monsters_green_dying->indexes[monsters_green_dying->quantity-1];
    monsters_green_dying->animation_frames[monster_to_destroy_index] = monsters_green_dying->animation_frames[monsters_green_dying->quantity-1];
    monsters_green_dying->time_since_last_frame[monster_to_destroy_index] = monsters_green_dying->time_since_last_frame[monsters_green_dying->quantity-1];
    monsters_green_dying->quantity--;
}

bool monsters_init() {
    return monsters_green_init();
}

const Monsters_array* monsters_get_monsters_green_array() {
    return monsters_green_array;
}

const Monsters_alive* monsters_get_monsters_green_alive() {
    return monsters_green_alive;
}

const Monsters_dying* monsters_get_monsters_green_dying(void) {
   return monsters_green_dying;
}

void monsters_close() {
    free(monsters_green_alive->indexes);
    free(monsters_green_dying->indexes);
    free(monsters_green_dying->animation_frames);
    free(monsters_green_array->monsters);
    free(monsters_green_alive);
    free(monsters_green_dying);
    free(monsters_green_array);
}