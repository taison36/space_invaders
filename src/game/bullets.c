#include "bullets.h"

Bullet_array *bullet_array = NULL;
u32 last_time_created_bullet;
u32 last_time_moved_bullets;

const u8 BULLET_TIME_MOVE_INTERVAL = 20;
const u32 BULLET_CREATION_INTERVAL = 300;
const u8 BULLET_PIXEL_MOVE_STEP = 6;
const u8 BULLET_LENGTH = 4;

i32 bullets_check_collision(const Bullet bullet, const Monsters_array *monsters_array, const Monsters_alive *monsters_alive) {
    for (i32 i = 0; i < monsters_alive->quantity; i++) {
        const Monster *monster = &monsters_array->monsters[monsters_alive->indexes[i]];

        bool is_hit =
            bullet.coordinates.x >= monster->coordinates.x &&
            bullet.coordinates.x <= monster->coordinates.x + MONSTERS_WIDTH &&
            bullet.coordinates.y >= monster->coordinates.y &&
            bullet.coordinates.y <= monster->coordinates.y + MONSTERS_HEIGHT;

        if (is_hit) {
            return i;
        }
    }
    return -1;
}

void bullets_movement_and_collision_check(const Monsters_array *monsters_array,const Monsters_alive *monsters_alive, const Monsters_dying *monsters_dying){
    const u32 cur_time = SDL_GetTicks();
    if ( cur_time - last_time_moved_bullets > BULLET_TIME_MOVE_INTERVAL) {
        i32 hit = -1;
        for (u32 i = 0; i < bullet_array->quantity; i++) {
            bullet_array->bullets[i].coordinates.y -= BULLET_PIXEL_MOVE_STEP;
            if ((hit = bullets_check_collision(bullet_array->bullets[i], monsters_array, monsters_alive)) >= 0) {
                // call monster api
                monsters_kill_green_monster(hit);
            }
        }
        last_time_moved_bullets = cur_time;
    }
}

bool bullets_array_add(const i32 main_player_x, const i32 main_player_y, u32 quantity_new_bullets) {
    // If I want to delete a bullet, then all others bullets must be moved in the array. So the Solution is to change the data structure. I don't move "deleted" bullets. Just overwrite them.
    bool success = true;
    const Bullet new_bullet = {main_player_x + (MAIN_PLAYER_WIDTH/2) , main_player_y};

    for (u32 i = 0; i < bullet_array->quantity && quantity_new_bullets > 0; i++) {
        if (bullet_array->bullets[i].coordinates.y <= 0) {
            bullet_array->bullets[i] = new_bullet;
            quantity_new_bullets--;
        }
    }

    while (bullet_array->capacity <= bullet_array->quantity + quantity_new_bullets) {
        bullet_array->capacity *= 2;
        Bullet *temp = realloc(bullet_array->bullets, bullet_array->capacity * sizeof(Bullet));
        if (temp == NULL) {
            fprintf(stderr, "ERROR: couldn't realloc memory for bullets");
            success = false;
        } else {
            bullet_array->bullets = temp;
        }
    }

    for (;quantity_new_bullets > 0; quantity_new_bullets--) {
        bullet_array->bullets[bullet_array->quantity++] = new_bullet;
    }

    return success;
}

bool bullets_create_new(const Coordinates main_player_coordinates) {
    bool success = true;
    const u32 current_time = SDL_GetTicks();

    if (current_time - last_time_created_bullet >= BULLET_CREATION_INTERVAL) {
        const u32 quantity_new_bullets = (current_time - last_time_created_bullet) / BULLET_CREATION_INTERVAL;
        if (!bullets_array_add((i32) main_player_coordinates.x, (i32) main_player_coordinates.y, quantity_new_bullets)) {
            success = false;
        }
        last_time_created_bullet = current_time;
    }

    return success;
}

const Bullet_array * bullets_get_bullet_array() {
    return bullet_array;
}

bool bullets_init() {
    bullet_array = malloc(sizeof(Bullet_array));
    if (bullet_array == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array\n");
        return false;
    }

    bullet_array->quantity = 0;
    bullet_array->capacity = 20;
    bullet_array->bullets = malloc(sizeof(Bullet) * bullet_array->capacity);
    if (bullet_array->bullets == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array->bullets\n");
        free(bullet_array);
        bullet_array = NULL;
        return false;
    }

    last_time_created_bullet = SDL_GetTicks();
    last_time_moved_bullets = SDL_GetTicks();

    return true;
}

void bullets_close() {
    if (bullet_array != NULL) {
        if (bullet_array->bullets != NULL) {
            free(bullet_array->bullets);
        }
        free(bullet_array);
    }
}
